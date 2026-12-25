// Unicorn. What it does is in toy.h. It never talks: it answers like a horse.
#include <KidsToys.h>
#include "toy.h"

KT_TOY toy;

void setup() { kt::start(&toy, CLIPS, 0); }

void loop() { kt::run(); }
