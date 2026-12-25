// Include this from a toy's sketch. It adds the real motors, microphone, speaker, lights and touch pads.
#pragma once
#include "kt_core.h"
#ifdef ARDUINO
namespace kt {
struct Wiring {
  int touch[2] = {5, 6};  // copper foil behind the plastic, -1 for none
  int lights = 7;         // data wire of the lights
  int lightCount = 1;
  int battery = 8;        // middle of the two 100k resistors
  int volume = 70;        // 0 to 100. Keep it low: small ears are close to the toy
  int (*senses)(int what) = nullptr;  // a toy's own sensors, read through Body::extra(1, 2, ...)
};
void start(Toy *toy, const Clip *clips, int clipCount, const Wiring &wiring = Wiring());
void run();  // call from loop()
}  // namespace kt
#endif
