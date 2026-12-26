// Puppy trainer: the puppy knows no tricks at first. A child teaches it the way real dogs are taught:
// say "puppy school", wait until it does something, and pat its head if that was right.
#pragma once
#include "clips.h"
#include "kt_core.h"
using namespace kt;

enum PuppyJoint { LEG_FL, LEG_FR, LEG_BL, LEG_BR, NOD, TILT, TAIL };
// Legs: 0 is straight down, + swings the foot back. The limits keep its belly 14 mm off the floor, so that no finger
// gets caught under it. Only the front right one goes higher, to shake hands.
//                                 name        plug lo   hi  home speed sign mid holds
static const Joint PUPPY_JOINTS[] = {{"leg_fl", 0, -50, 18, 0, 240, 1, 0, true},   {"leg_fr", 1, -75, 18, 0, 240, -1, 0, true},
                                     {"leg_bl", 2, -50, 50, 0, 240, 1, 0, true},   {"leg_br", 3, -50, 50, 0, 240, -1, 0, true},
                                     {"head_nod", 4, -25, 25, 0, 180, 1, 0, false}, {"head_tilt", 5, -20, 20, 0, 160, 1, 0, false},
                                     {"tail", 6, -15, 15, 0, 300, 1, 0, false}};

enum PuppyPhrase { P_SIT, P_DOWN, P_PAW, P_BOW, P_DANCE, P_SPEAK, TRICKS, P_HELLO = TRICKS, P_SCHOOL, P_GOOD, P_NO, P_WALK, P_STOP, P_NIGHT, P_FORGET };
static const Phrase PUPPY_PHRASES[] = {{P_SIT, "sit down"},        {P_SIT, "sit puppy"},     {P_DOWN, "lie down"},      {P_PAW, "shake hands"},    {P_PAW, "give me your paw"}, {P_BOW, "take a bow"},
                                       {P_DANCE, "dance puppy"},   {P_SPEAK, "speak puppy"}, {P_HELLO, "hello puppy"},  {P_HELLO, "come here puppy"}, {P_SCHOOL, "puppy school"}, {P_SCHOOL, "learn a trick"},
                                       {P_GOOD, "good dog"},       {P_GOOD, "good puppy"},   {P_NO, "no puppy"},        {P_NO, "try again"},       {P_WALK, "go for a walk"},   {P_STOP, "stop puppy"},
                                       {P_NIGHT, "good night puppy"}, {P_FORGET, "forget your tricks"}};

#define STAND(t, ms) mv(t, LEG_FL, 0, ms), mv(t, LEG_FR, 0, ms), mv(t, LEG_BL, 0, ms), mv(t, LEG_BR, 0, ms), mv(t, NOD, 0, ms)
KT_ACT(puSit, "sit", mv(0, LEG_BL, -50, 700), mv(0, LEG_BR, -50, 700), mv(0, LEG_FL, 4, 700), mv(0, LEG_FR, 4, 700), mv(300, NOD, -12, 400), snd(900, PANT), mv(1000, TAIL, 15, 150), mv(1200, TAIL, -15, 200), mv(1450, TAIL, 15, 200),
       mv(1700, TAIL, -15, 200), mv(1950, TAIL, 0, 200), STAND(3200, 1200))
KT_ACT(puDown, "lie down", mv(0, LEG_FL, -50, 900), mv(0, LEG_FR, -50, 900), mv(0, LEG_BL, 50, 900), mv(0, LEG_BR, 50, 900), mv(900, NOD, 16, 600), snd(1300, WHINE), STAND(3600, 900))
KT_ACT(puPaw, "shake hands", mv(0, LEG_BL, -50, 700), mv(0, LEG_BR, -20, 700), mv(0, LEG_FL, -22, 700), mv(0, LEG_FR, -22, 700), mv(0, NOD, -20, 700), mv(900, LEG_FR, -70, 400), snd(1100, YIP), mv(1500, LEG_FR, -56, 200), mv(1750, LEG_FR, -70, 200),
       mv(2000, LEG_FR, -56, 200), mv(2250, LEG_FR, -70, 200), mv(3000, LEG_FR, -22, 400), STAND(3500, 1200))
KT_ACT(puBow, "bow", mv(0, LEG_FL, -50, 700), mv(0, LEG_FR, -50, 700), mv(0, LEG_BL, 8, 700), mv(0, LEG_BR, 8, 700), mv(300, NOD, -18, 400), mv(700, TAIL, 15, 150), mv(900, TAIL, -15, 200), mv(1150, TAIL, 15, 200), mv(1400, TAIL, 0, 200),
       snd(1500, BARK), STAND(2500, 700))
#define SHIMMY(t) mv(t, LEG_FL, 18, 160), mv(t, LEG_BR, 18, 160), mv(t, LEG_FR, -18, 160), mv(t, LEG_BL, -18, 160), mv(t, TILT, 16, 160), mv(t + 200, LEG_FL, -18, 180), mv(t + 200, LEG_BR, -18, 180), mv(t + 200, LEG_FR, 18, 180), mv(t + 200, LEG_BL, 18, 180), \
    mv(t + 200, TILT, -16, 180)
KT_ACT(puDance, "dance", snd(0, FANFARE), SHIMMY(0), SHIMMY(420), SHIMMY(840), snd(1000, FANFARE), SHIMMY(1260), SHIMMY(1680), mv(2100, TILT, 0, 200), STAND(2100, 300))
KT_ACT(puSpeak, "speak", mv(0, NOD, -16, 150), snd(50, BARK), mv(250, NOD, 0, 120), mv(450, NOD, -16, 120), snd(480, BARK), mv(700, NOD, 0, 120), mv(900, NOD, -16, 120), snd(930, BARK), mv(1200, NOD, 0, 200))
KT_ACT(puWag, "happy", snd(0, YIP), mv(0, TAIL, 15, 90), mv(150, TAIL, -15, 170), mv(330, TAIL, 15, 170), mv(510, TAIL, -15, 170), mv(690, TAIL, 15, 170), mv(870, TAIL, -15, 170), mv(1050, TAIL, 15, 170), mv(1230, TAIL, 0, 90),
       mv(0, NOD, -14, 250), mv(1100, NOD, 0, 250), snd(700, PANT))
KT_ACT(puTilt, "puzzled", mv(0, TILT, 20, 300), snd(200, WHINE), mv(1400, TILT, -20, 500), mv(2300, TILT, 0, 300))
KT_ACT(puForgot, "doesn't know it", mv(0, TILT, 20, 300), say(300, FORGOT), mv(1800, TILT, 0, 300))
KT_ACT(puSniff, "sniff", mv(0, NOD, 22, 500), snd(400, SNIFF), mv(900, NOD, 14, 150), snd(1100, SNIFF), mv(1100, NOD, 22, 150), mv(1700, NOD, 0, 500))
KT_ACT(puScratch, "wag", mv(0, TAIL, 15, 200), mv(250, TAIL, -15, 250), mv(520, TAIL, 15, 250), mv(800, TAIL, 0, 200), mv(0, TILT, 10, 300), mv(700, TILT, 0, 300))
KT_ACT(puJump, "startled", snd(0, YIP), mv(0, NOD, -20, 100), mv(0, TAIL, -15, 100), mv(900, NOD, 0, 300), mv(900, TAIL, 0, 300), snd(1000, BARK))

class Puppy : public Toy {
 public:
  Puppy() : Toy(PUPPY_JOINTS, 7) {}
  const char *name() const override { return "Puppy trainer"; }
  const Phrase *phrases(int &n) const override {
    n = sizeof(PUPPY_PHRASES) / sizeof(PUPPY_PHRASES[0]);
    return PUPPY_PHRASES;
  }
  void on(const Event &e) override {
    if (e.kind == HEARD) {
      walking_ = 0;
      if (e.id < TRICKS) {
        if (school_ >= 0) { wanted_ = e.id; }  // it still has to be shown which one that is
        if (known_ & (1 << e.id)) play(*trick(e.id));
        else if (school_ < 0) play(puForgot);
        return;
      }
      switch (e.id) {
        case P_HELLO: play(puWag); break;
        case P_SCHOOL: school(); break;
        case P_GOOD: school_ >= 0 && offered_ ? learn() : play(puWag); break;
        case P_NO: if (school_ >= 0) wait_ = 0.3f; else play(puTilt); break;
        case P_WALK: stopAct(); walking_ = 6; break;
        case P_STOP: school_ = -1; stopAct(); homeAll(400); body()->sound(YIP); break;
        case P_NIGHT: sleep(); break;
        case P_FORGET: known_ = 0; play(puTilt); break;
      }
    } else if (e.kind == TOUCHED) {
      if (school_ >= 0 && offered_) learn(); else if (!busy()) play(puWag);
    } else if (e.kind == LIFTED) {
      walking_ = 0;
      stopAct();
      homeAll(300);
    } else if (e.kind == LOUD) {
      if (!busy() && school_ < 0 && walking_ <= 0) play(puJump);
    } else if (e.kind == WOKE) {
      play(puWag);
    } else if (e.kind == SLEPT) {
      school_ = -1;
      walking_ = 0;
      moveTo(LEG_FL, -72, 1400); moveTo(LEG_FR, -72, 1400); moveTo(LEG_BL, 72, 1400); moveTo(LEG_BR, 72, 1400);
      moveTo(NOD, 18, 1800); moveTo(TAIL, 0, 300); moveTo(TILT, 0, 300);
      body()->sound(YAWN);
    }
  }
  void every(float dt) override {
    if (walking_ > 0) {
      walking_ -= dt;
      step_ += dt * 2 * 3.14159f * 2.2f;
      // A quick shuffle: feet push back slowly and swing forward fast.
      float a = swing(step_), b = swing(step_ + 3.14159f);
      setNow(LEG_FL, a); setNow(LEG_BR, a); setNow(LEG_FR, b); setNow(LEG_BL, b);
      setNow(TAIL, 25 * sinf(step_ * 1.5f));
      if (walking_ <= 0) homeAll(300);
    }
    if (school_ >= 0 && !busy() && !body()->talking()) {
      wait_ -= dt;
      if (wait_ <= 0) {
        if (++shown_ > 2 * TRICKS) { school_ = -1; play(puTilt); return; }
        do school_ = (school_ + 1) % TRICKS; while (known_ != ALL && (known_ & (1 << school_)));
        offered_ = true;
        play(*trick(school_));
        wait_ = 4;  // time to say yes
      }
    }
  }
  void idle() override {
    if (school_ >= 0 || walking_ > 0) return;
    static const Act *const some[] = {&puSniff, &puTilt, &puScratch, &puSpeak, &puScratch};
    playOne(some, 5);
  }
  int known() const { return known_; }
  bool atSchool() const { return school_ >= 0; }

 private:
  static const int ALL = (1 << TRICKS) - 1;
  static float swing(float p) {
    float u = fmodf(p, 6.28319f) / 6.28319f;
    return u < 0.5f ? -17 + 34 * (u / 0.5f) : 17 - 34 * ((u - 0.5f) / 0.5f);
  }
  static const Act *trick(int id) {
    static const Act *const all[] = {&puSit, &puDown, &puPaw, &puBow, &puDance, &puSpeak};
    return all[id];
  }
  void school() {
    stopAct();
    body()->clip(CLASS);
    school_ = chance(TRICKS);
    shown_ = 0;
    offered_ = false;
    wait_ = 0.6f;
  }
  void learn() {
    known_ |= 1 << school_;
    school_ = -1;
    offered_ = false;
    stopAct();
    homeAll(500);
    body()->clip(LEARNED);
    glow(0x4F4, 2500);
  }
  int known_ = 0, school_ = -1, wanted_ = -1, shown_ = 0;
  bool offered_ = false;
  float wait_ = 0, walking_ = 0, step_ = 0;
};
#define KT_TOY Puppy
