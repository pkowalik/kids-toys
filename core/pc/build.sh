#!/bin/sh
# build.sh toys/NN-name  ->  builds the pretend version of that toy as /tmp/play-NN-name (or $2)
cd "$(dirname "$0")/../.."
g++ -std=c++17 -O1 -Wall -Wextra -Wno-missing-field-initializers -I core/KidsToys/src -DTOY="\"$(ls $PWD/$1/firmware/*/toy.h)\"" core/pc/play.cpp core/KidsToys/src/kt_core.cpp core/KidsToys/src/kt_synth.cpp -o "${2:-/tmp/play-$(basename "$1")}"
