// Treasure crab: scuttles sideways, hides behind its claws, and says "warmer" or "colder"
// while a child carries it around looking for a little treasure chest that sends out a radio signal.
#pragma once
#include "clips.h"
#include "kt_core.h"
using namespace kt;

enum CrabJoint { CLAW_L, CLAW_R, EYES, WHEEL_F, WHEEL_B };
// Claws: 0 rests at the side, 60 covers the face. The wheels are motors that turn all the way round:
// their "angle" is a speed, from -90 (full one way) to 90 (full the other way), and 0 is stopped.
//                                name        plug lo   hi  home speed sign mid holds
static const Joint CRAB_JOINTS[] = {{"claw_l", 0, 0, 60, 0, 200, 1, 30, false},
                                    {"claw_r", 1, 0, 60, 0, 200, -1, 30, false},
                                    {"eyes", 2, -30, 30, 0, 160, 1, 0, false},
                                    {"wheel_f", 3, -90, 90, 0, 900, 1, 0, false},
                                    {"wheel_b", 4, -90, 90, 0, 900, 1, 0, false}};

enum CrabPhrase { P_HELLO, P_FIND, P_STOP, P_DANCE, P_HIDE, P_LEFT, P_RIGHT, P_PINCH, P_NIGHT };
static const Phrase CRAB_PHRASES[] = {{P_HELLO, "hello crab"},      {P_FIND, "find the treasure"}, {P_FIND, "treasure hunt"}, {P_STOP, "stop looking"},     {P_DANCE, "dance crab"},
                                      {P_HIDE, "time to hide"},     {P_HIDE, "hide crab"},         {P_LEFT, "go left"},       {P_RIGHT, "go right"},        {P_PINCH, "snap your claws"},
                                      {P_NIGHT, "good night crab"}};

// Signal of the chest, from Body::extra(): 0 = not heard for a while, otherwise 1 (far) to 100 (touching)
enum { FEEL_CHEST = 1 };

#define GO(t, f, b) mv(t, WHEEL_F, f, 0), mv(t, WHEEL_B, b, 0)
KT_ACT(crHello, "hello", snd(0, BUBBLES), mv(0, EYES, 25, 300), mv(500, CLAW_L, 40, 250), mv(500, CLAW_R, 40, 250), snd(700, CLICKS), mv(900, CLAW_L, 0, 250), mv(900, CLAW_R, 0, 250), say(1000, HELLO), mv(1300, EYES, 0, 300))
KT_ACT(crDance, "dance", snd(0, FANFARE), lit(0, 0x4CF, 4000), GO(0, 70, 70), mv(0, CLAW_L, 50, 250), GO(450, -70, -70), mv(450, CLAW_L, 0, 250), mv(450, CLAW_R, 50, 250), GO(1000, 70, 70), mv(1000, CLAW_R, 0, 250), mv(1000, CLAW_L, 50, 250), snd(1100, FANFARE),
       GO(1550, -70, -70), mv(1550, CLAW_L, 0, 250), mv(1550, CLAW_R, 50, 250), GO(2000, 70, -70), mv(2100, CLAW_R, 0, 250), GO(2900, 0, 0), snd(3000, CLICKS))
KT_ACT(crHide, "hide", snd(0, YIP), mv(0, CLAW_L, 60, 300), mv(0, CLAW_R, 60, 300), mv(0, EYES, -30, 300), mv(2600, EYES, 20, 700), mv(3400, CLAW_L, 0, 500), mv(3400, CLAW_R, 0, 500), snd(3400, BUBBLES), mv(4000, EYES, 0, 300))
KT_ACT(crPinch, "snap", say(0, PINCH), snd(200, CLICKS), mv(0, CLAW_L, 35, 150), mv(180, CLAW_L, 5, 150), mv(360, CLAW_R, 35, 150), mv(540, CLAW_R, 5, 150), mv(720, CLAW_L, 35, 150), mv(720, CLAW_R, 35, 150), mv(900, CLAW_L, 0, 200), mv(900, CLAW_R, 0, 200))
KT_ACT(crLeft, "scuttle left", snd(0, CLICKS), GO(0, 65, 65), GO(1300, 0, 0), mv(1400, EYES, 20, 200), mv(1800, EYES, 0, 200))
KT_ACT(crRight, "scuttle right", snd(0, CLICKS), GO(0, -65, -65), GO(1300, 0, 0), mv(1400, EYES, 20, 200), mv(1800, EYES, 0, 200))
KT_ACT(crFound, "found it", snd(0, FOUND), say(500, GOTIT), lit(0, 0xFD2, 5000), mv(0, EYES, 30, 150), mv(0, CLAW_L, 55, 250), mv(0, CLAW_R, 55, 250), mv(500, CLAW_L, 5, 250), mv(500, CLAW_R, 5, 250), mv(1000, CLAW_L, 55, 250), mv(1000, CLAW_R, 55, 250),
       mv(1500, CLAW_L, 0, 250), mv(1500, CLAW_R, 0, 250), snd(2600, FANFARE), mv(3000, EYES, 0, 400))
KT_ACT(crPeek, "peek", mv(0, EYES, 28, 400), mv(900, EYES, -10, 500), mv(1600, EYES, 0, 300))
KT_ACT(crBubble, "bubbles", snd(0, BUBBLES), mv(0, EYES, 12, 300), mv(600, EYES, 0, 300))
KT_ACT(crClick, "clicks", snd(0, CLICKS), mv(0, CLAW_R, 20, 150), mv(200, CLAW_R, 0, 200))
KT_ACT(crScuttle, "scuttle", snd(0, CLICKS), GO(0, 55, 55), GO(600, 0, 0), mv(700, EYES, 20, 250), GO(1500, -55, -55), GO(2100, 0, 0), mv(2200, EYES, 0, 250))

class Crab : public Toy {
 public:
  Crab() : Toy(CRAB_JOINTS, 5) {}
  const char *name() const override { return "Treasure crab"; }
  const Phrase *phrases(int &n) const override {
    n = sizeof(CRAB_PHRASES) / sizeof(CRAB_PHRASES[0]);
    return CRAB_PHRASES;
  }
  void on(const Event &e) override {
    if (e.kind == HEARD) {
      stopWheels();
      if (hunting_ && e.id != P_STOP && e.id != P_NIGHT) return;
      switch (e.id) {
        case P_HELLO: play(crHello); break;
        case P_FIND: hunt(); break;
        case P_STOP: hunting_ = false; play(crBubble); break;
        case P_DANCE: rolling(crDance); break;
        case P_HIDE: play(crHide); break;
        case P_LEFT: rolling(crLeft); break;
        case P_RIGHT: rolling(crRight); break;
        case P_PINCH: play(crPinch); break;
        case P_NIGHT: hunting_ = false; sleep(); break;
      }
    } else if (e.kind == TOUCHED) {
      stopWheels();
      if (!hunting_ && !busy()) play(e.id == 0 ? crPinch : crHide);
    } else if (e.kind == LIFTED) {
      carried_ = true;
      stopWheels();
    } else if (e.kind == PUT_DOWN) {
      carried_ = false;
    } else if (e.kind == LOUD) {
      if (!hunting_ && !busy()) play(crHide);
    } else if (e.kind == WOKE) {
      play(crHello);
    } else if (e.kind == SLEPT) {
      hunting_ = false;
      stopWheels();
      homeAll(900);
      moveTo(EYES, -30, 1500);
      body()->clip(BYE);
    }
  }
  void every(float dt) override {
    if (!hunting_ || busy() || body()->talking()) return;
    int now = body()->extra(FEEL_CHEST);
    smooth_ += (now - smooth_) * (now > smooth_ ? 0.05f : 0.03f);
    ask_ -= dt;
    if (smooth_ > 88) {
      hunting_ = false;
      play(crFound);
      return;
    }
    if (ask_ > 0) return;
    ask_ = smooth_ > 65 ? 1.6f : 3.0f;
    if (now == 0 && smooth_ < 3) {
      if (++silent_ >= 4) { hunting_ = false; body()->clip(LOST); }
      else body()->clip(COLD);
      return;
    }
    silent_ = 0;
    float change = smooth_ - told_;
    told_ = smooth_;
    moveTo(EYES, -30 + smooth_ * 0.6f, 400);  // the eyes go up as it gets warmer
    glow(smooth_ > 65 ? 0xF20 : smooth_ > 35 ? 0xFA0 : 0x26F, 1400);
    if (smooth_ > 72) body()->clip(HOT);
    else if (change > 4) { body()->sound(WARMER); body()->clip(WARMER_); }
    else if (change < -4) { body()->sound(COLDER); body()->clip(COLDER_); }
    else body()->sound(smooth_ > 40 ? BEEP_UP : TICK);
  }
  void idle() override {
    if (hunting_) return;
    static const Act *const some[] = {&crPeek, &crBubble, &crClick, &crScuttle};
    const Act *a = some[chance(4)];
    if (a == &crScuttle) rolling(*a); else play(*a);
  }
  bool hunting() const { return hunting_; }

 private:
  void rolling(const Act &a) { if (!carried_) play(a); else play(crBubble); }
  void stopWheels() {
    if (busy()) stopAct();
    moveTo(WHEEL_F, 0, 0);
    moveTo(WHEEL_B, 0, 0);
  }
  void hunt() {
    hunting_ = true;
    smooth_ = told_ = (float)body()->extra(FEEL_CHEST);
    silent_ = 0;
    ask_ = 4;
    body()->clip(START);
  }
  bool hunting_ = false, carried_ = false;
  float smooth_ = 0, told_ = 0, ask_ = 0;
  int silent_ = 0;
};
#define KT_TOY Crab
