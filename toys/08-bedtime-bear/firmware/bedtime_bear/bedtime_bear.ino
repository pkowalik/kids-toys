// Bedtime bear. What it does is in toy.h, what it says is in voice.txt.
#include <KidsToys.h>
#include "toy.h"

Bear toy;

void setup() {
  kt::Wiring w;
  w.volume = 55;  // it stands next to somebody's bed
  kt::start(&toy, CLIPS, sizeof(CLIPS) / sizeof(CLIPS[0]), w);
}

void loop() { kt::run(); }
