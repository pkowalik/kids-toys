// Runs a toy's real code on a computer: reads a little play script, writes what the toy did.
//   g++ -std=c++17 -I core/KidsToys/src -DTOY='"toys/01-unicorn/firmware/unicorn/toy.h"' core/pc/play.cpp core/KidsToys/src/kt_core.cpp core/KidsToys/src/kt_synth.cpp -o play
//   ./play script.txt trace.csv sound.wav
// A script has lines such as:  1.5 hear walk   |   4 touch 0   |   5 letgo 0   |   6 loud   |   7 lift   |   8 down   |   9 see 1   |   9 feel 0 1 0   |   20 end
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "kt_core.h"
#include TOY

using namespace kt;

struct PcBody : Body {
  std::vector<float> us = std::vector<float>(16, 0.f);
  std::vector<int16_t> track;
  double now = 0, until = 0;
  int rgb[3] = {0, 0, 0};
  std::string note;
  std::vector<int16_t> said;
  int extras[8] = {};
  void servo(int c, float u) override { if (c >= 0 && c < 16) us[c] = u; }
  void put(const std::vector<int16_t> &s) {
    size_t at = (size_t)(std::max(now, until) * RATE);
    if (track.size() < at + s.size()) track.resize(at + s.size(), 0);
    std::copy(s.begin(), s.end(), track.begin() + at);
    until = (double)(at + s.size()) / RATE;
  }
  void sound(int id) override {
    std::vector<int16_t> s(synth(id, nullptr, 0));
    s.resize(synth(id, s.data(), (int)s.size()));
    put(s);
    note += std::string(" sound:") + soundName(id);
  }
  void clip(int id) override {
    if (id < 0 || id >= (int)(sizeof(CLIPS) / sizeof(CLIPS[0]))) { note += " BADCLIP"; return; }
    std::vector<int16_t> s;
    Adpcm d;
    for (uint32_t i = 0; i < CLIPS[id].bytes; i++) {
      s.push_back(gentle(d.next(CLIPS[id].data[i] & 15)));
      s.push_back(gentle(d.next(CLIPS[id].data[i] >> 4)));
    }
    put(s);
    note += std::string(" says:\"") + CLIPS[id].words + "\"";
  }
  void hush() override {
    track.resize(std::min(track.size(), (size_t)(now * RATE)));
    until = now;
  }
  bool talking() override { return now < until; }
  void light(uint8_t r, uint8_t g, uint8_t b) override { rgb[0] = r; rgb[1] = g; rgb[2] = b; }
  void record(int ms) override { said.assign(ms * RATE / 1000, 0); note += " records"; }
  void playBack(float) override {
    std::vector<int16_t> s(RATE);
    s.resize(synth(SQUAWK, s.data(), (int)s.size()));
    put(s);
    note += " repeats";
    said.clear();
  }
  float g[4] = {0, 0, 0, 0};  // what the motion board feels, once the script has a "feel x y z" line
  bool sensor = true;
  bool feelsLift() override { return sensor; }
  int extra(int w) override { return w >= 0 && w < 8 ? extras[w] : 0; }
};

struct Line { double t; std::string what, rest; };

int main(int argc, char **argv) {
  if (argc < 3) { std::cerr << "play script.txt trace.csv [sound.wav] [seed]\n"; return 2; }
  std::ifstream in(argv[1]);
  std::vector<Line> todo;
  double end = 10;
  for (std::string s; std::getline(in, s);) {
    std::istringstream l(s);
    Line x;
    if (!(l >> x.t >> x.what)) continue;
    std::getline(l, x.rest);
    x.rest.erase(0, x.rest.find_first_not_of(' ') == std::string::npos ? x.rest.size() : x.rest.find_first_not_of(' '));
    if (x.what == "end") end = x.t; else todo.push_back(x);
  }
  KT_TOY toy;
  PcBody body;
  int np = 0;
  const Phrase *ph = toy.phrases(np);
  FILE *out = fopen(argv[2], "w");
  fprintf(out, "t");
  for (int j = 0; j < toy.joints(); j++) fprintf(out, ",%s", toy.joint(j).name);
  for (int c = 0; c < 16; c++) fprintf(out, ",us%d", c);
  fprintf(out, ",r,g,b,asleep,note\n");
  toy.begin(&body, argc > 4 ? atoi(argv[4]) : 7);
  size_t k = 0;
  const double dt = 0.02;
  for (int step = 0; step * dt <= end; step++) {
    body.now = step * dt;
    for (; k < todo.size() && todo[k].t <= body.now; k++) {
      const Line &x = todo[k];
      body.note += " <" + x.what + (x.rest.empty() ? "" : " " + x.rest) + ">";
      if (x.what == "hear") {
        bool ok = false;
        for (int i = 0; i < np && !ok; i++) if (x.rest == ph[i].words) { toy.tell({HEARD, ph[i].id}); ok = true; }
        if (!ok) { std::cerr << "not one of its phrases: " << x.rest << "\n"; return 1; }
      } else if (x.what == "touch") toy.tell({TOUCHED, atoi(x.rest.c_str())});
      else if (x.what == "letgo") toy.tell({LET_GO, atoi(x.rest.c_str())});
      else if (x.what == "loud") toy.tell({LOUD, 0});
      else if (x.what == "lift") toy.tell({LIFTED, 0});
      else if (x.what == "down") toy.tell({PUT_DOWN, 0});
      else if (x.what == "feel") { sscanf(x.rest.c_str(), "%f %f %f", body.g, body.g + 1, body.g + 2); body.g[3] = 1; }
      else if (x.what == "nosensor") body.sensor = false;
      else if (x.what == "see") toy.tell({SEEN, atoi(x.rest.c_str())});
      else if (x.what == "volts") toy.battery((float)atof(x.rest.c_str()));
      else if (x.what == "extra") { int a, b; if (sscanf(x.rest.c_str(), "%d %d", &a, &b) == 2) body.extras[a & 7] = b; }
      else { std::cerr << "unknown word in script: " << x.what << "\n"; return 1; }
    }
    if (body.g[3] > 0) toy.feel(body.g[0], body.g[1], body.g[2]);
    toy.tick((float)dt);
    fprintf(out, "%.2f", body.now);
    for (int j = 0; j < toy.joints(); j++) fprintf(out, ",%.2f", toy.at(j));
    for (int c = 0; c < 16; c++) fprintf(out, ",%.0f", body.us[c]);
    std::string q = body.note;
    std::replace(q.begin(), q.end(), ',', ';');
    fprintf(out, ",%d,%d,%d,%d,%s\n", body.rgb[0], body.rgb[1], body.rgb[2], toy.asleep(), q.c_str());
    if (!body.note.empty()) printf("%6.2f %s\n", body.now, body.note.c_str());
    body.note.clear();
  }
  fclose(out);
  if (argc > 3) {
    body.track.resize((size_t)(end * RATE), 0);
    FILE *w = fopen(argv[3], "wb");
    uint32_t n = body.track.size() * 2, r = RATE, br = RATE * 2, z = 36 + n, sixteen = 16;
    uint16_t one = 1, two = 2, bits = 16;
    fwrite("RIFF", 1, 4, w); fwrite(&z, 4, 1, w); fwrite("WAVEfmt ", 1, 8, w); fwrite(&sixteen, 4, 1, w); fwrite(&one, 2, 1, w); fwrite(&one, 2, 1, w);
    fwrite(&r, 4, 1, w); fwrite(&br, 4, 1, w); fwrite(&two, 2, 1, w); fwrite(&bits, 2, 1, w); fwrite("data", 1, 4, w); fwrite(&n, 4, 1, w);
    fwrite(body.track.data(), 2, body.track.size(), w);
    fclose(w);
  }
  return 0;
}
