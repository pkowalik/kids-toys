// Treasure crab. What it does is in toy.h, what it says is in voice.txt.
// The treasure chest has its own tiny board and program, ../treasure_chest.
#include <BLEDevice.h>
#include <KidsToys.h>
#include "toy.h"

static const char *CHEST = "KT-CHEST";
static volatile int strength = -127;
static volatile uint32_t heardAt = 0;

class Ears : public BLEAdvertisedDeviceCallbacks {
  void onResult(BLEAdvertisedDevice d) override {
    if (!d.haveName() || d.getName() != CHEST) return;  // every other device around is ignored
    strength = d.getRSSI();
    heardAt = millis();
  }
};

// Turns the radio strength into 1 (far) to 100 (next to it). Walls and bodies soak it up, so it is only a hint.
static int feel(int what) {
  if (what != FEEL_CHEST || heardAt == 0 || millis() - heardAt > 6000) return 0;
  return constrain(map(strength, -92, -42, 1, 100), 1, 100);
}

Crab toy;

static void listen(void *) {
  BLEScan *scan = BLEDevice::getScan();
  static Ears ears;
  scan->setAdvertisedDeviceCallbacks(&ears, true);
  scan->setActiveScan(false);
  scan->setInterval(100);
  scan->setWindow(60);
  while (true) {
    if (toy.hunting()) {
      scan->start(1, false);
      scan->clearResults();
    } else {
      delay(300);  // the radio only listens during a treasure hunt
    }
  }
}

void setup() {
  kt::Wiring w;
  w.senses = feel;
  kt::start(&toy, CLIPS, sizeof(CLIPS) / sizeof(CLIPS[0]), w);
  BLEDevice::init("");
  xTaskCreatePinnedToCore(listen, "chest", 6144, nullptr, 1, nullptr, 0);
}

void loop() { kt::run(); }
