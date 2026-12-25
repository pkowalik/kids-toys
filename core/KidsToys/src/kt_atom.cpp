// The real toy: M5Stack Atom EchoS3R (ears, mouth, brain) and a PCA9685 servo board.
#if defined(ARDUINO)
#include <Adafruit_NeoPixel.h>
#include <Arduino.h>
#include <Wire.h>
#include <esp_task_wdt.h>
#include "ESP_I2S.h"
#include "ESP_SR.h"
#include "KidsToys.h"

namespace kt {

// Fixed inside the Atom EchoS3R (M5Stack's pin map)
static const int CODEC_SDA = 45, CODEC_SCL = 0, I2S_OUT = 48, I2S_IN = 4, I2S_WS = 3, I2S_BCK = 17, I2S_MCK = 11, AMP_ON = 18;
// The Grove plug on its side goes to the servo board
static const int GROVE_SDA = 2, GROVE_SCL = 1;
static const uint8_t CODEC = 0x18, SERVOS = 0x40, MOTION = 0x18;
static const int REC_MAX = RATE * 4;

static I2SClass i2s;
static Adafruit_NeoPixel *lights = nullptr;
static Toy *toy = nullptr;
static Wiring wiring;
static const Clip *clips = nullptr;
static int clipCount = 0;

static QueueHandle_t heard;        // phrase ids from the listening task
static volatile bool speaking = false, stopNow = false;
static volatile uint32_t quietUntil = 0;  // don't listen to our own voice
static volatile int recWant = 0, recHave = 0;
static volatile float loudness = 0;
static int16_t *recBuf = nullptr;
struct Play {
  uint8_t kind;  // 0 sound, 1 clip, 2 recording
  int id;
  float pitch;
};
static QueueHandle_t toPlay;

static bool codecWrite(uint8_t reg, uint8_t v) {
  Wire.beginTransmission(CODEC);
  Wire.write(reg);
  Wire.write(v);
  return Wire.endTransmission() == 0;
}

static bool startCodec() {
  Wire.begin(CODEC_SDA, CODEC_SCL, 100000);
  // Clock comes from the bit clock (16 kHz x 32), multiplied by 8. Ears and mouth both on.
  bool ok = codecWrite(0x00, 0x80) && codecWrite(0x01, 0xBF) && codecWrite(0x02, 0x18) && codecWrite(0x0D, 0x01);
  codecWrite(0x0E, 0x02);
  codecWrite(0x14, 0x1A);  // microphone gain 30 dB
  codecWrite(0x17, 0xBF);
  codecWrite(0x1C, 0x6A);
  codecWrite(0x12, 0x00);
  codecWrite(0x13, 0x10);
  codecWrite(0x37, 0x08);
  int v = constrain(wiring.volume, 0, 100);
  codecWrite(0x32, (uint8_t)(0x50 + v * (0xBF - 0x50) / 100));  // never above 0 dB
  pinMode(AMP_ON, OUTPUT);
  digitalWrite(AMP_ON, HIGH);
  return ok;
}

// ---- mouth

static void writeStereo(const int16_t *mono, int n) {
  static int16_t two[512];
  while (n > 0) {
    int k = n > 256 ? 256 : n;
    for (int i = 0; i < k; i++) two[2 * i] = two[2 * i + 1] = mono[i];
    i2s.write((const uint8_t *)two, k * 4);
    mono += k;
    n -= k;
  }
}

static void mouthTask(void *) {
  Play p;
  int16_t chunk[256];
  while (true) {
    if (xQueueReceive(toPlay, &p, portMAX_DELAY) != pdTRUE) continue;
    speaking = true;
    stopNow = false;
    if (p.kind == 0) {
      int n = synth(p.id, nullptr, 0);
      int16_t *buf = (int16_t *)ps_malloc(n * 2 + 2);
      if (buf) {
        synth(p.id, buf, n);
        for (int i = 0; i < n && !stopNow; i += 256) writeStereo(buf + i, min(256, n - i));
        free(buf);
      }
    } else if (p.kind == 1 && p.id >= 0 && p.id < clipCount) {
      Adpcm d;
      int k = 0;
      for (uint32_t i = 0; i < clips[p.id].bytes && !stopNow; i++) {
        uint8_t b = clips[p.id].data[i];
        chunk[k++] = gentle(d.next(b & 15));
        chunk[k++] = gentle(d.next(b >> 4));
        if (k == 256) {
          writeStereo(chunk, k);
          k = 0;
        }
      }
      writeStereo(chunk, k);
    } else if (p.kind == 2 && recBuf) {
      // Played faster, a voice sounds like a parrot's. Then it is wiped.
      int k = 0;
      for (float at = 0; at < recHave - 1 && !stopNow; at += p.pitch) {
        int i = (int)at;
        float f = at - i;
        chunk[k++] = gentle((int32_t)((recBuf[i] * (1 - f) + recBuf[i + 1] * f) * 1.5f));
        if (k == 256) {
          writeStereo(chunk, k);
          k = 0;
        }
      }
      writeStereo(chunk, k);
      memset(recBuf, 0, REC_MAX * 2);
      recHave = 0;
    }
    memset(chunk, 0, sizeof chunk);
    for (int i = 0; i < 6; i++) writeStereo(chunk, 256);
    quietUntil = millis() + 250;
    if (uxQueueMessagesWaiting(toPlay) == 0) speaking = false;
  }
}

// ---- ears

static esp_err_t hearSamples(void *, void *out, size_t len, size_t *got, uint32_t) {
  *got = i2s.readBytes((char *)out, len);
  int16_t *s = (int16_t *)out;
  int n = *got / 4;
  bool mine = speaking || millis() < quietUntil;
  int64_t sum = 0;
  for (int i = 0; i < n; i++) {
    int16_t v = s[2 * i];
    if (recWant > 0 && recBuf && !mine) {
      if (recHave < REC_MAX) recBuf[recHave++] = v;
      recWant--;
    }
    sum += (int32_t)v * v;
    if (mine) s[2 * i] = 0;
    s[2 * i + 1] = 0;
  }
  loudness = mine || n == 0 ? 0 : sqrtf((float)(sum / n));
  return ESP_OK;
}

static void onSpeech(void *, sr_event_t event, int id, int) {
  if (event == SR_EVENT_COMMAND) xQueueSend(heard, &id, 0);
  sr_set_mode(SR_MODE_COMMAND);  // always listening for its own phrases, with no wake word
}

static bool startEars() {
  int n = 0;
  const Phrase *list = toy->phrases(n);
  sr_cmd_t *cmds = (sr_cmd_t *)calloc(n, sizeof(sr_cmd_t));
  for (int i = 0; i < n; i++) {
    cmds[i].command_id = list[i].id;
    strlcpy(cmds[i].str, list[i].words, SR_CMD_STR_LEN_MAX);
  }
  esp_err_t e = sr_start(hearSamples, nullptr, SR_CHANNELS_STEREO, SR_MODE_COMMAND, "MN", cmds, n, onSpeech, nullptr);
  free(cmds);
  return e == ESP_OK;
}

// ---- body

static bool motors = false;
static void pca(uint8_t reg, uint8_t v) {
  Wire1.beginTransmission(SERVOS);
  Wire1.write(reg);
  Wire1.write(v);
  Wire1.endTransmission();
}

static bool startMotors() {
  Wire1.begin(GROVE_SDA, GROVE_SCL, 400000);
  Wire1.beginTransmission(SERVOS);
  if (Wire1.endTransmission() != 0) return false;
  pca(0xFD, 0x10);  // everything off before anything else
  pca(0x00, 0x10);
  pca(0xFE, 121);  // 50 pulses a second
  pca(0x00, 0x20);
  delay(2);
  return true;
}

class AtomBody : public Body {
 public:
  void servo(int ch, float us) override {
    if (!motors || ch < 0 || ch > 15) return;
    uint16_t off = us <= 0 ? 0 : (uint16_t)(us * 4096 / 20000);
    // Starting each motor's pulse at a different time keeps the battery from being hit all at once.
    uint16_t on = us <= 0 ? 0 : ch * 170;
    if (us > 0) off += on;
    Wire1.beginTransmission(SERVOS);
    Wire1.write(0x06 + 4 * ch);
    Wire1.write(on & 255);
    Wire1.write(on >> 8);
    Wire1.write(off & 255);
    Wire1.write(us <= 0 ? 0x10 : off >> 8);
    Wire1.endTransmission();
  }
  void queue(uint8_t kind, int id, float pitch = 1) {
    Play p = {kind, id, pitch};
    if (xQueueSend(toPlay, &p, 0) == pdTRUE) speaking = true;
  }
  void sound(int id) override { queue(0, id); }
  void clip(int id) override { queue(1, id); }
  void hush() override {
    xQueueReset(toPlay);
    stopNow = true;
  }
  bool talking() override { return speaking; }
  void light(uint8_t r, uint8_t g, uint8_t b) override {
    for (int i = 0; i < wiring.lightCount; i++) lights->setPixelColor(i, r, g, b);
    lights->show();
  }
  void record(int ms) override {
    recHave = 0;
    recWant = min((int)(ms * (RATE / 1000)), REC_MAX);
  }
  void playBack(float pitch) override {
    recWant = 0;
    queue(2, 0, pitch);
  }
  int extra(int what) override { return what == 0 ? (int)loudness : wiring.senses ? wiring.senses(what) : 0; }
};
static AtomBody body;

// ---- touch, motion and battery

struct Pad {
  float calm = 0;
  int count = 0;
  bool on = false;
};
static Pad pads[2];

static void feelTouch() {
  for (int i = 0; i < 2; i++) {
    if (wiring.touch[i] < 0) continue;
    float v = touchRead(wiring.touch[i]);  // goes up when a hand comes near
    Pad &p = pads[i];
    if (p.calm == 0) p.calm = v;
    bool near = v > p.calm * 1.06f;
    if (!near) p.calm += (v - p.calm) * 0.01f;
    else p.calm += (v - p.calm) * 0.0005f;  // a pad that is stuck "on" slowly lets go
    p.count = near == p.on ? 0 : p.count + 1;
    if (p.count >= 4) {
      p.on = near;
      p.count = 0;
      toy->tell({p.on ? TOUCHED : LET_GO, i});
    }
  }
}

static bool motion = false;
static void startMotion() {
  Wire1.beginTransmission(MOTION);
  Wire1.write(0x0F);
  if (Wire1.endTransmission(false) != 0 || Wire1.requestFrom((int)MOTION, 1) != 1 || Wire1.read() != 0x33) return;  // LIS3DH
  Wire1.beginTransmission(MOTION);
  Wire1.write(0x20);
  Wire1.write(0x57);
  Wire1.endTransmission();
  motion = true;
}

static void feelMotion() {
  if (!motion) return;
  Wire1.beginTransmission(MOTION);
  Wire1.write(0x28 | 0x80);
  if (Wire1.endTransmission(false) != 0 || Wire1.requestFrom((int)MOTION, 6) != 6) return;
  int16_t a[3];
  for (int i = 0; i < 3; i++) {
    uint8_t lo = Wire1.read();
    a[i] = (int16_t)(lo | (Wire1.read() << 8));
  }
  static int tipped = 0;
  static bool up = false;
  bool tip = a[2] < 11000;  // more than about 45 degrees from level (1 g is 16384)
  tipped = tip == up ? 0 : tipped + 1;
  if (tipped >= 5) {
    up = tip;
    tipped = 0;
    toy->tell({up ? LIFTED : PUT_DOWN, 0});
  }
}

void start(Toy *t, const Clip *c, int count, const Wiring &w) {
  Serial.begin(115200);
  toy = t;
  clips = c;
  clipCount = count;
  wiring = w;
  motors = startMotors();
  startMotion();
  lights = new Adafruit_NeoPixel(w.lightCount, w.lights, NEO_GRB + NEO_KHZ800);
  lights->begin();
  lights->show();
  heard = xQueueCreate(4, sizeof(int));
  toPlay = xQueueCreate(6, sizeof(Play));
  recBuf = (int16_t *)ps_calloc(REC_MAX, 2);

  i2s.setPins(I2S_BCK, I2S_WS, I2S_OUT, I2S_IN, I2S_MCK);
  bool sound = i2s.begin(I2S_MODE_STD, RATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO);
  sound = startCodec() && sound;
  xTaskCreatePinnedToCore(mouthTask, "mouth", 6144, nullptr, 6, nullptr, 1);
  bool ears = sound && startEars();
  Serial.printf("%s: motors %s, sound %s, ears %s, motion %s\n", t->name(), motors ? "ok" : "NOT FOUND", sound ? "ok" : "NOT FOUND",
                ears ? "ok" : "NOT STARTED (was the speech model uploaded?)", motion ? "ok" : "not fitted");
  toy->begin(&body, esp_random());
  // If the program ever hangs, the chip restarts, and the first thing it does is switch the motors off.
  esp_task_wdt_config_t dog = {.timeout_ms = 4000, .idle_core_mask = 0, .trigger_panic = true};
  if (esp_task_wdt_reconfigure(&dog) != ESP_OK) esp_task_wdt_init(&dog);
  esp_task_wdt_add(nullptr);
}

// Type "t 2 5" in the Serial Monitor to turn joint 2 by 5 degrees more, "j 2 90" to move it, "p walk" to pretend to hear it.
static void bench() {
  static String line;
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch != '\n' && ch != '\r') {
      if (line.length() < 80) line += ch;
      continue;
    }
    int j;
    float d;
    if (sscanf(line.c_str(), "j %d %f", &j, &d) == 2) toy->moveTo(j, d, 600);
    else if (sscanf(line.c_str(), "t %d %f", &j, &d) == 2 && j >= 0 && j < toy->joints()) toy->trim(j, d), toy->moveTo(j, toy->at(j) + 0.1f, 100);
    else if (line.startsWith("p ")) {
      int n;
      const Phrase *list = toy->phrases(n);
      for (int i = 0; i < n; i++)
        if (line.substring(2).equalsIgnoreCase(list[i].words)) {
          toy->tell({HEARD, list[i].id});
          break;
        }
    } else if (line == "home") toy->homeAll(800);
    line = "";
  }
}

void run() {
  static uint32_t last = millis(), slow = 0;
  uint32_t now = millis();
  if (now - last < 20) {
    delay(1);
    return;
  }
  float dt = min(0.06f, (now - last) * 0.001f);
  last = now;
  int id;
  while (xQueueReceive(heard, &id, 0) == pdTRUE) {
    Serial.printf("heard phrase %d\n", id);
    toy->tell({HEARD, id});
  }
  static float usual = 300;
  static uint32_t loudAt = 0;
  float l = loudness;
  if (l > 9000 && l > usual * 8 && now - loudAt > 4000) {
    loudAt = now;
    toy->tell({LOUD, 0});
  }
  usual += (max(l, 100.0f) - usual) * 0.01f;
  feelTouch();
  bench();
  if (now - slow > 1000) {
    slow = now;
    if (wiring.battery >= 0) toy->battery(analogReadMilliVolts(wiring.battery) * 0.002f);
  }
  feelMotion();
  toy->tick(dt);
  esp_task_wdt_reset();
}

}  // namespace kt
#endif
