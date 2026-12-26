// Stompy dinosaur: waddles, stomps, answers a roar with a roar, and is a little bit shy.
#pragma once
#include "clips.h"
#include "kt_core.h"
using namespace kt;

enum DinoJoint { HIP_L, HIP_R, FOOT_L, FOOT_R, JAW, TAIL };
//                                name     plug lo   hi  home speed sign mid holds
static const Joint DINO_JOINTS[] = {{"hip_l", 0, -20, 20, 0, 200, 1, 0, true},  {"hip_r", 1, -20, 20, 0, 200, 1, 0, true},
                                    {"foot_l", 2, -25, 25, 0, 220, 1, 0, true}, {"foot_r", 3, -25, 25, 0, 220, 1, 0, true},
                                    {"jaw", 4, 0, 14, 0, 220, 1, 10, false},    {"tail", 5, -20, 20, 0, 160, 1, 0, false}};

enum DinoPhrase { P_HELLO, P_WALK, P_BACK, P_STOP, P_ROAR, P_STOMP, P_DANCE, P_HUNGRY, P_TURN, P_HIDE, P_GOOD, P_NIGHT };
static const Phrase DINO_PHRASES[] = {{P_HELLO, "hello dinosaur"},  {P_WALK, "walk dinosaur"},     {P_WALK, "go forward"},      {P_BACK, "walk backwards"}, {P_BACK, "go back"},
                                      {P_STOP, "stop dinosaur"},    {P_ROAR, "roar dinosaur"},     {P_ROAR, "can you roar"},    {P_STOMP, "stomp your feet"}, {P_DANCE, "dance dinosaur"},
                                      {P_HUNGRY, "are you hungry"}, {P_TURN, "turn around"},       {P_HIDE, "time to hide"},    {P_GOOD, "good dinosaur"},  {P_GOOD, "i love you"},
                                      {P_NIGHT, "good night dinosaur"}};

// Leaning onto one foot lifts the other: the same trick a penguin uses.
#define LEAN(t, a, ms) mv(t, FOOT_L, a, ms), mv(t, FOOT_R, a, ms)
KT_ACT(diHello, "hello", say(0, HELLO), mv(0, JAW, 14, 200), mv(500, JAW, 0, 200), mv(800, JAW, 14, 150), mv(1100, JAW, 0, 150), mv(0, TAIL, 20, 300), mv(400, TAIL, -20, 500), mv(1000, TAIL, 0, 300))
KT_ACT(diRoar, "roar", mv(0, TAIL, 20, 400), snd(200, ROAR), mv(200, JAW, 14, 250), lit(200, 0xF80, 1600), LEAN(300, 8, 300), LEAN(800, -8, 400), LEAN(1300, 0, 300), mv(1500, JAW, 0, 300), mv(1500, TAIL, 0, 400))
KT_ACT(diAnswer, "answers a roar", say(0, SCARY), mv(0, JAW, 10, 200), mv(1200, JAW, 0, 200), snd(2300, ROAR), mv(2600, JAW, 14, 250), lit(2600, 0xF80, 1600), LEAN(2700, 9, 300), LEAN(3200, -9, 400), LEAN(3700, 0, 300), mv(4000, JAW, 0, 300))
KT_ACT(diStomp, "stomp", LEAN(0, 16, 250), LEAN(300, 0, 90), snd(380, STOMP), LEAN(700, -16, 250), LEAN(1000, 0, 90), snd(1080, STOMP), LEAN(1400, 16, 250), LEAN(1700, 0, 90), snd(1780, STOMP), LEAN(2100, -16, 250),
       LEAN(2400, 0, 90), snd(2480, STOMP), snd(2700, GIGGLE))
KT_ACT(diDance, "dance", snd(0, FANFARE), lit(0, 0x5F5, 4000), LEAN(0, 10, 250), mv(0, TAIL, 20, 250), LEAN(350, -10, 350), mv(350, TAIL, -20, 350), LEAN(800, 10, 350), mv(800, TAIL, 20, 350), snd(900, FANFARE),
       mv(1250, HIP_L, 18, 250), mv(1250, HIP_R, 18, 250), LEAN(1250, 0, 250), mv(1650, HIP_L, -18, 350), mv(1650, HIP_R, -18, 350), mv(2100, HIP_L, 18, 350), mv(2100, HIP_R, 18, 350), mv(2550, HIP_L, 0, 250),
       mv(2550, HIP_R, 0, 250), mv(2550, TAIL, 0, 250), snd(2700, ROAR), mv(2700, JAW, 14, 200), mv(3800, JAW, 0, 300))
KT_ACT(diMunch, "hungry", say(0, YUM), mv(300, JAW, 14, 150), mv(550, JAW, 0, 150), mv(800, JAW, 14, 150), mv(1050, JAW, 0, 150), snd(2300, MUNCH), mv(2500, JAW, 14, 120), mv(2700, JAW, 0, 120), mv(2900, JAW, 14, 120), mv(3100, JAW, 0, 120))
KT_ACT(diTickle, "tickled", say(0, TICKLE), LEAN(0, 7, 150), LEAN(200, -7, 200), LEAN(450, 7, 200), LEAN(700, -7, 200), LEAN(950, 0, 150), mv(0, TAIL, 20, 150), mv(200, TAIL, -20, 250), mv(500, TAIL, 20, 250), mv(800, TAIL, 0, 200))
KT_ACT(diHide, "hides", snd(0, YIP), mv(0, HIP_L, 28, 400), mv(0, HIP_R, 28, 400), mv(0, TAIL, -20, 300), snd(1500, WHINE), mv(3200, HIP_L, 0, 600), mv(3200, HIP_R, 0, 600), mv(3200, TAIL, 0, 500), snd(3600, SNIFF))
KT_ACT(diSway, "tail", mv(0, TAIL, 20, 700), mv(900, TAIL, -20, 1100), mv(2200, TAIL, 0, 600))
KT_ACT(diGrunt, "grunt", snd(0, GRUNT), mv(0, JAW, 8, 150), mv(300, JAW, 0, 200))
KT_ACT(diSniff, "sniff", snd(0, SNIFF), LEAN(0, 5, 400), LEAN(700, 0, 400))

class Dino : public Toy {
 public:
  Dino() : Toy(DINO_JOINTS, 6) {}
  const char *name() const override { return "Stompy dinosaur"; }
  const Phrase *phrases(int &n) const override {
    n = sizeof(DINO_PHRASES) / sizeof(DINO_PHRASES[0]);
    return DINO_PHRASES;
  }
  void on(const Event &e) override {
    if (e.kind == HEARD) {
      if (way_ != 0) halt();
      switch (e.id) {
        case P_HELLO: play(diHello); break;
        case P_WALK: walk(1, 0, 7); break;
        case P_BACK: walk(-1, 0, 5); break;
        case P_TURN: walk(1, 1, 6); break;
        case P_STOP: play(diGrunt); break;
        case P_ROAR: play(diRoar); break;
        case P_STOMP: play(diStomp); break;
        case P_DANCE: play(diDance); break;
        case P_HUNGRY: play(diMunch); break;
        case P_HIDE: play(diHide); break;
        case P_GOOD: play(diTickle); break;
        case P_NIGHT: sleep(); break;
      }
    } else if (e.kind == TOUCHED) {
      if (way_ != 0) halt();
      play(diTickle);
    } else if (e.kind == LOUD) {
      if (!busy() && way_ == 0) play(chance(3) ? diAnswer : diHide);
    } else if (e.kind == LIFTED) {
      halt();
    } else if (e.kind == WOKE) {
      play(diHello);
    } else if (e.kind == SLEPT) {
      way_ = 0;
      homeAll(600);
      moveTo(TAIL, 20, 1200);
      body()->sound(YAWN);
    }
  }
  void walk(int way, int turn, float seconds) {
    stopAct();
    way_ = way;
    turn_ = turn;
    left_ = seconds;
  }
  void every(float dt) override {
    if (way_ == 0) return;
    left_ -= dt;
    if (left_ <= 0) return halt();
    float before = sinf(phase_);
    phase_ += dt * 6.28319f * (turn_ ? 0.5f : PACE);
    // Lean onto one foot, and turn at the hips while the other is in the air.
    float lean = (turn_ ? 16.0f : LEANS) * sinf(phase_), step = STRIDE * -sinf(phase_ - 1.5708f) * (float)way_;
    setNow(FOOT_L, lean);
    setNow(FOOT_R, lean);
    setNow(HIP_L, turn_ ? step * 0.6f : step);
    setNow(HIP_R, turn_ ? step * -0.6f : step);
    setNow(TAIL, -20 * sinf(phase_));
    if ((before > 0) != (sinf(phase_) > 0) && !body()->talking()) body()->sound(STOMP);
  }
  void idle() override {
    if (way_ != 0) return;
    static const Act *const some[] = {&diSway, &diGrunt, &diSniff, &diSway};
    playOne(some, 4);
  }

  float PACE = 1.0f, LEANS = 13, STRIDE = 18;  // steps a second and degrees, found in the simulation

 private:
  void halt() {
    way_ = 0;
    homeAll(400);
  }
  int way_ = 0, turn_ = 0;
  float left_ = 0, phase_ = 0;
};
#define KT_TOY Dino
