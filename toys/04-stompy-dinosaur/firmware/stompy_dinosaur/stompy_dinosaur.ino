// Stompy dinosaur. What it does is in toy.h, what it says is in voice.txt.
#include <KidsToys.h>
#include "toy.h"

KT_TOY toy;

void setup() { kt::start(&toy, CLIPS, sizeof(CLIPS) / sizeof(CLIPS[0])); }

void loop() { kt::run(); }
