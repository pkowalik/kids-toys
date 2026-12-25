// Copycat parrot: repeats what children say in a silly voice, dances and tells terrible jokes.
#pragma once
#include "clips.h"
#include "kt_core.h"
using namespace kt;

enum ParrotJoint { NOD, BEAK, WINGS, SWAY };
//                                  name        plug lo   hi  home speed sign mid holds
static const Joint PARROT_JOINTS[] = {{"head_nod", 0, -20, 11, 0, 200, 1, 0, false},
                                      {"beak", 1, 0, 8, 0, 300, 1, 4, false},
                                      {"wings", 2, 0, 45, 0, 300, 1, 22, false},
                                      {"sway", 3, -15, 15, 0, 90, 1, 0, false}};

enum ParrotPhrase { P_HELLO, P_COPY, P_DANCE, P_PRETTY, P_CRACKER, P_JOKE, P_SQUAWK, P_FLY, P_NIGHT, P_QUIET };
static const Phrase PARROT_PHRASES[] = {{P_HELLO, "hello parrot"},     {P_COPY, "copy me"},          {P_COPY, "say what i say"},   {P_COPY, "repeat after me"}, {P_DANCE, "dance parrot"},
                                        {P_DANCE, "let us dance"},     {P_PRETTY, "pretty bird"},    {P_CRACKER, "want a cracker"}, {P_JOKE, "tell me a joke"}, {P_JOKE, "another joke"},
                                        {P_SQUAWK, "make a noise"},    {P_FLY, "flap your wings"},   {P_NIGHT, "good night parrot"}, {P_QUIET, "be quiet parrot"}};

KT_ACT(paHello, "hello", snd(0, SQUAWK), mv(0, WINGS, 45, 200), mv(400, WINGS, 0, 300), mv(500, NOD, 11, 150), mv(700, NOD, -10, 150), mv(900, NOD, 0, 150), say(500, HELLO))
KT_ACT(paReady, "your turn", mv(0, NOD, -12, 200), mv(0, SWAY, 12, 400), say(0, READY), then(1500, 1))
KT_ACT(paDance, "dance", snd(0, FANFARE), lit(0, 0xF6F, 4500), mv(0, SWAY, 15, 280), mv(0, NOD, 11, 200), mv(300, NOD, -12, 200), mv(300, SWAY, -15, 400), mv(600, NOD, 11, 200), mv(750, SWAY, 15, 400),
       mv(900, NOD, -12, 200), snd(900, FANFARE), mv(1200, SWAY, -15, 400), mv(1200, WINGS, 45, 200), mv(1450, WINGS, 0, 200), mv(1650, SWAY, 15, 400), mv(1700, WINGS, 45, 200), mv(1950, WINGS, 0, 200),
       snd(1900, FANFARE), mv(2100, SWAY, -15, 400), mv(2100, NOD, 11, 200), mv(2400, NOD, -12, 200), mv(2700, SWAY, 0, 300), mv(2700, NOD, 0, 300), snd(3000, SQUAWK))
KT_ACT(paPretty, "proud", mv(0, WINGS, 30, 400), mv(0, NOD, -18, 400), say(200, PRETTY), mv(2200, WINGS, 0, 500), mv(2200, NOD, 0, 400), snd(2300, WHISTLE))
KT_ACT(paCracker, "cracker", mv(0, SWAY, 10, 250), mv(300, SWAY, -10, 350), say(100, CRACKER), snd(2300, MUNCH), mv(2300, NOD, 11, 200), mv(2700, NOD, -3, 200), mv(3100, NOD, 11, 200), mv(3500, NOD, 0, 300), mv(700, SWAY, 0, 250))
KT_ACT(paSquawk, "squawk", snd(0, SQUAWK), mv(0, NOD, -15, 120), mv(0, WINGS, 30, 150), snd(300, SQUAWK), mv(500, WINGS, 0, 200), mv(500, NOD, 0, 200))
KT_ACT(paFly, "flap", snd(0, FLUTTER), mv(0, WINGS, 45, 160), mv(200, WINGS, 5, 160), mv(400, WINGS, 45, 160), mv(600, WINGS, 5, 160), mv(800, WINGS, 45, 160), mv(1000, WINGS, 0, 200), snd(1100, SQUAWK))
KT_ACT(paWhistle, "whistle", snd(0, WHISTLE), mv(0, SWAY, 8, 400), mv(500, SWAY, 0, 400))
KT_ACT(paTilt, "tilt", mv(0, SWAY, -13, 350), mv(900, SWAY, 0, 400))
KT_ACT(paPreen, "preen", mv(0, NOD, 11, 400), mv(0, WINGS, 18, 300), snd(500, CLICKS), mv(700, NOD, 0, 150), mv(850, NOD, 11, 150), mv(1000, NOD, 0, 150), mv(1300, NOD, 0, 400), mv(1300, WINGS, 0, 400))
KT_ACT(paStartle, "startled", snd(0, SQUAWK), mv(0, WINGS, 45, 120), mv(0, NOD, -20, 120), mv(900, WINGS, 0, 400), mv(900, NOD, 0, 400))

class Parrot : public Toy {
 public:
  static constexpr float LISTEN = 3.0f;  // seconds it listens for in the copying game
  Parrot() : Toy(PARROT_JOINTS, 4) {}
  const char *name() const override { return "Copycat parrot"; }
  const Phrase *phrases(int &n) const override {
    n = sizeof(PARROT_PHRASES) / sizeof(PARROT_PHRASES[0]);
    return PARROT_PHRASES;
  }
  void on(const Event &e) override {
    if (e.kind == HEARD && copying()) return;  // in the game every word is there to be copied
    if (e.kind == HEARD) {
      switch (e.id) {
        case P_HELLO: play(paHello); break;
        case P_COPY: turns_ = 3; play(paReady); break;
        case P_DANCE: play(paDance); break;
        case P_PRETTY: play(paPretty); break;
        case P_CRACKER: play(paCracker); break;
        case P_JOKE: body()->clip(JOKE1 + joke_++ % 3); break;
        case P_SQUAWK: play(paSquawk); break;
        case P_FLY: play(paFly); break;
        case P_NIGHT: sleep(); break;
        case P_QUIET: quietAfter = 60; moveTo(NOD, 10, 500); break;
      }
    } else if (e.kind == TOUCHED) {
      if (e.id == 0) play(paPretty);
      else { turns_ = 3; listening_ = 0; play(paReady); }  // the tummy starts the copying game
    } else if (e.kind == LOUD) {
      if (!busy() && !copying()) play(paStartle);
    } else if (e.kind == WOKE) {
      quietAfter = 6;
      play(paHello);
    } else if (e.kind == SLEPT) {
      turns_ = 0;
      listening_ = 0;
      body()->clip(NIGHT);
      moveTo(NOD, 11, 1500);
      moveTo(WINGS, 0, 500);
      moveTo(SWAY, 0, 500);
    } else if (e.kind == SPOKE) {
      moveTo(BEAK, 0, 120);
      if (repeating_) {
        repeating_ = false;
        if (--turns_ > 0) play(paReady);
        else play(paWhistle);
      }
    }
  }
  void doIt(int code) override {
    if (code != 1) return;
    body()->record((int)(LISTEN * 1000));
    listening_ = LISTEN;
    glow(0x2F4, LISTEN * 1000);  // green while it listens
  }
  void every(float dt) override {
    if (listening_ > 0 && (listening_ -= dt) <= 0) {
      repeating_ = true;
      moveTo(SWAY, 0, 200);
      body()->playBack(1.45f);
    }
    if (body()->talking()) {  // the beak moves with the words
      beakIn_ -= dt;
      if (beakIn_ <= 0) {
        beakIn_ = 0.10f + chance(8) * 0.01f;
        open_ = !open_;
        moveTo(BEAK, open_ ? 5.0f + chance(4) : 0, 80);
      }
    }
  }
  void idle() override {
    if (copying()) return;
    static const Act *const some[] = {&paTilt, &paPreen, &paWhistle, &paTilt};
    playOne(some, 4);
  }
  bool copying() const { return turns_ > 0; }

 private:
  int turns_ = 0, joke_ = 0;
  float listening_ = 0, beakIn_ = 0;
  bool repeating_ = false, open_ = false;
};
#define KT_TOY Parrot
