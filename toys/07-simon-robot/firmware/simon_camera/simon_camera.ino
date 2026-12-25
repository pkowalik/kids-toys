// The eye of the Simon Says robot, on an M5Stack AtomS3R-CAM.
// It compares each tiny grey picture with the one before and answers with three numbers:
// how much of the picture is moving (0 to 100), how light it is (0 to 100), and 1 when the camera works.
// Pictures are never sent, shown or stored, and Wi-Fi and Bluetooth stay off.
#include <Arduino.h>
#include <Wire.h>
#include "esp_camera.h"

// AtomS3R-CAM (GC0308) pins, from M5Stack's pin map
#define CAM_POWER 18
static const int SDA_PLUG = 2, SCL_PLUG = 1;  // Grove plug, to the same two wires as the robot's brain
static const uint8_t ADDRESS = 0x42;
static const int W = 160, H = 120, CELL = 8, GW = W / CELL, GH = H / CELL;

static volatile uint8_t answer[3] = {0, 0, 0};

static void onAsk() {
  uint8_t a[3] = {answer[0], answer[1], answer[2]};
  Wire.write(a, 3);
}

static bool startCamera() {
  pinMode(CAM_POWER, OUTPUT);
  digitalWrite(CAM_POWER, LOW);  // low switches the camera on
  delay(200);
  camera_config_t c = {};
  c.pin_pwdn = -1;
  c.pin_reset = -1;
  c.pin_xclk = 21;
  c.pin_sccb_sda = 12;
  c.pin_sccb_scl = 9;
  c.pin_d7 = 13;
  c.pin_d6 = 11;
  c.pin_d5 = 17;
  c.pin_d4 = 4;
  c.pin_d3 = 48;
  c.pin_d2 = 46;
  c.pin_d1 = 42;
  c.pin_d0 = 3;
  c.pin_vsync = 10;
  c.pin_href = 14;
  c.pin_pclk = 40;
  c.xclk_freq_hz = 20000000;
  c.ledc_timer = LEDC_TIMER_0;
  c.ledc_channel = LEDC_CHANNEL_0;
  c.pixel_format = PIXFORMAT_GRAYSCALE;
  c.frame_size = FRAMESIZE_QQVGA;
  c.fb_count = 2;
  c.fb_location = CAMERA_FB_IN_PSRAM;
  c.grab_mode = CAMERA_GRAB_LATEST;
  return esp_camera_init(&c) == ESP_OK;
}

void setup() {
  Serial.begin(115200);
  Wire.onRequest(onAsk);
  Wire.begin(ADDRESS, SDA_PLUG, SCL_PLUG, 0);
  bool ok = startCamera();
  answer[2] = ok;
  Serial.println(ok ? "camera ok" : "camera NOT FOUND");
}

void loop() {
  if (!answer[2]) {
    delay(1000);
    return;
  }
  static float before[GW * GH];
  static bool have = false;
  camera_fb_t *f = esp_camera_fb_get();
  if (!f) return;
  float now[GW * GH] = {0};
  float light = 0;
  if (f->len >= (size_t)(W * H)) {
    for (int y = 0; y < H; y++)
      for (int x = 0; x < W; x++) now[y / CELL * GW + x / CELL] += f->buf[y * W + x];
  }
  esp_camera_fb_return(f);
  for (float &v : now) {
    v /= CELL * CELL;
    light += v;
  }
  light /= GW * GH;
  // Take out a change that is the same everywhere: a cloud or a lamp isn't somebody moving.
  float shift = 0;
  int moving = 0;
  if (have) {
    for (int i = 0; i < GW * GH; i++) shift += now[i] - before[i];
    shift /= GW * GH;
    for (int i = 0; i < GW * GH; i++)
      if (fabsf(now[i] - before[i] - shift) > 7) moving++;
  }
  memcpy(before, now, sizeof before);
  have = true;
  static float smooth = 0;
  float m = 100.0f * moving / (GW * GH) * 3;  // a third of the picture is as much as a child fills
  smooth += (min(m, 100.0f) - smooth) * 0.5f;
  answer[0] = (uint8_t)smooth;
  answer[1] = (uint8_t)(light * 100 / 255);
  static uint32_t said = 0;
  if (millis() - said > 500) {
    said = millis();
    Serial.printf("moving %d  light %d\n", answer[0], answer[1]);
  }
  delay(90);
}
