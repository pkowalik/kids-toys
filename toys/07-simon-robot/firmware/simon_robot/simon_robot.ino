// Simon Says robot. What it does is in toy.h, what it says is in voice.txt.
// The camera is a second small board with its own program, ../simon_camera.
#include <KidsToys.h>
#include <Wire.h>
#include "toy.h"

static const uint8_t CAMERA = 0x42;

// Asks the camera board three numbers, ten times a second: how much moves, how light it is, and whether it works.
static int see(int what) {
  static uint8_t got[3] = {0, 0, 0};
  static uint32_t last = 0;
  if (millis() - last >= 100) {
    last = millis();
    if (Wire1.requestFrom((int)CAMERA, 3) == 3) {
      for (int i = 0; i < 3; i++) got[i] = Wire1.read();
    } else {
      got[0] = got[2] = 0;
    }
  }
  return what >= 1 && what <= 3 ? got[what - 1] : 0;
}

Simon toy;

void setup() {
  kt::Wiring w;
  w.senses = see;
  kt::start(&toy, CLIPS, sizeof(CLIPS) / sizeof(CLIPS[0]), w);
}

void loop() { kt::run(); }
