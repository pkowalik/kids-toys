// Simon Says robot: calls out moves, and its camera sees who moves and who stands still.
// The camera board only ever reports how much is moving. Pictures never leave it and are never kept.
#pragma once
#include "clips.h"
#include "kt_core.h"
using namespace kt;

enum SimonJoint { ARM_L, ARM_R, TURN, WAIST };
// Arms: 0 hangs down, 90 points out to the side, 170 is straight up.
//                                 name        plug lo   hi  home speed sign mid holds
static const Joint SIMON_JOINTS[] = {{"arm_l", 0, 0, 170, 0, 260, 1, 85, false},
                                     {"arm_r", 1, 0, 170, 0, 260, -1, 85, false},
                                     {"head_turn", 2, -50, 50, 0, 170, 1, 0, false},
                                     {"waist", 3, -35, 35, 0, 130, 1, 0, false}};

enum SimonPhrase { P_HELLO, P_PLAY, P_STOP, P_RULES, P_DANCE, P_WAVE, P_NIGHT };
static const Phrase SIMON_PHRASES[] = {{P_HELLO, "hello robot"},   {P_PLAY, "let us play"},  {P_PLAY, "lets play"},     {P_PLAY, "play again"},     {P_PLAY, "simon says"},
                                       {P_STOP, "stop the game"},  {P_RULES, "how do we play"}, {P_DANCE, "dance robot"}, {P_WAVE, "wave to me"},     {P_NIGHT, "good night robot"}};

// What the camera board tells us through Body::extra()
enum { SEE_MOTION = 1, SEE_LIGHT = 2, SEE_READY = 3 };  // motion 0 to 100, light 0 to 100, 1 when the camera works

KT_ACT(siWave, "wave", mv(0, ARM_R, 160, 500), mv(550, ARM_R, 130, 180), mv(750, ARM_R, 165, 180), mv(950, ARM_R, 130, 180), mv(1150, ARM_R, 165, 180), mv(1400, ARM_R, 0, 600), mv(0, TURN, 15, 300), mv(1400, TURN, 0, 300))
KT_ACT(siHello, "hello", say(0, HELLO), mv(0, ARM_R, 160, 500), mv(550, ARM_R, 130, 180), mv(750, ARM_R, 165, 180), mv(950, ARM_R, 130, 180), mv(1150, ARM_R, 165, 180), mv(1400, ARM_R, 0, 600), lit(0, 0x4AF, 3000))
KT_ACT(siArms, "arms", mv(0, ARM_L, 165, 450), mv(0, ARM_R, 165, 450), mv(550, ARM_L, 110, 300), mv(550, ARM_R, 110, 300), mv(900, ARM_L, 165, 300), mv(900, ARM_R, 165, 300), mv(1250, ARM_L, 110, 300), mv(1250, ARM_R, 110, 300),
       mv(1650, ARM_L, 0, 600), mv(1650, ARM_R, 0, 600))
KT_ACT(siJump, "jump", mv(0, ARM_L, 90, 220), mv(0, ARM_R, 90, 220), mv(260, ARM_L, 0, 220), mv(260, ARM_R, 0, 220), snd(260, BEEP_UP), mv(600, ARM_L, 90, 220), mv(600, ARM_R, 90, 220), mv(860, ARM_L, 0, 220), mv(860, ARM_R, 0, 220),
       mv(1200, ARM_L, 90, 220), mv(1200, ARM_R, 90, 220), mv(1460, ARM_L, 0, 220), mv(1460, ARM_R, 0, 220))
KT_ACT(siDance, "dance", snd(0, FANFARE), lit(0, 0xF4F, 3600), mv(0, WAIST, 30, 300), mv(0, ARM_L, 90, 350), mv(400, WAIST, -30, 480), mv(400, ARM_L, 0, 350), mv(400, ARM_R, 90, 350), mv(950, WAIST, 30, 480), mv(950, ARM_L, 90, 350),
       mv(950, ARM_R, 0, 350), snd(1000, FANFARE), mv(1500, WAIST, -30, 480), mv(1500, ARM_L, 0, 350), mv(1500, ARM_R, 90, 350), mv(2050, WAIST, 0, 300), mv(2050, ARM_L, 165, 500), mv(2050, ARM_R, 165, 500), mv(2800, ARM_L, 0, 600), mv(2800, ARM_R, 0, 600))
KT_ACT(siWiggle, "wiggle", mv(0, WAIST, 25, 220), mv(0, TURN, -30, 220), mv(280, WAIST, -25, 400), mv(280, TURN, 30, 380), mv(720, WAIST, 25, 400), mv(720, TURN, -30, 380), mv(1160, WAIST, -25, 400), mv(1160, TURN, 30, 380), mv(1600, WAIST, 0, 250), mv(1600, TURN, 0, 250))
KT_ACT(siBird, "bird", mv(0, ARM_L, 100, 400), mv(0, ARM_R, 100, 400), mv(450, ARM_L, 60, 220), mv(450, ARM_R, 60, 220), mv(700, ARM_L, 110, 220), mv(700, ARM_R, 110, 220), mv(950, ARM_L, 60, 220), mv(950, ARM_R, 60, 220), mv(1200, ARM_L, 110, 220),
       mv(1200, ARM_R, 110, 220), snd(500, CHIRP), mv(1500, ARM_L, 0, 450), mv(1500, ARM_R, 0, 450))
KT_ACT(siTurn, "turn", mv(0, WAIST, 35, 500), mv(0, TURN, 45, 400), mv(700, WAIST, -35, 800), mv(700, TURN, -45, 700), mv(1700, WAIST, 0, 400), mv(1700, TURN, 0, 400))
KT_ACT(siCheer, "cheer", mv(0, ARM_L, 165, 400), mv(0, ARM_R, 165, 400), lit(0, 0x4F4, 1600), mv(900, ARM_L, 0, 600), mv(900, ARM_R, 0, 600))
KT_ACT(siCaught, "caught you", mv(0, ARM_R, 90, 350), mv(0, TURN, 20, 250), mv(500, TURN, -20, 350), mv(900, TURN, 0, 250), lit(0, 0xFA0, 1600), mv(1200, ARM_R, 0, 500))
KT_ACT(siChamp, "champion", snd(0, FANFARE), say(200, WIN), mv(0, ARM_L, 165, 400), mv(0, ARM_R, 165, 400), lit(0, 0xFD3, 4000), mv(700, WAIST, 25, 300), mv(1200, WAIST, -25, 450), mv(1800, WAIST, 0, 300), mv(2400, ARM_L, 0, 600), mv(2400, ARM_R, 0, 600), snd(2600, FANFARE))
KT_ACT(siLook, "look", mv(0, TURN, 35, 600), snd(500, TICK), mv(1100, TURN, -35, 800), snd(1700, TICK), mv(2200, TURN, 0, 500))
KT_ACT(siBeep, "beep", snd(0, BEEP_UP), mv(0, TURN, 10, 200), mv(400, TURN, 0, 200))
KT_ACT(siTilt, "stretch", mv(0, ARM_L, 60, 700), mv(0, ARM_R, 60, 700), mv(900, ARM_L, 0, 700), mv(900, ARM_R, 0, 700), snd(200, BEEP_DOWN))

class Simon : public Toy {
 public:
  static const int ROUNDS = 8;
  Simon() : Toy(SIMON_JOINTS, 4) {}
  const char *name() const override { return "Simon Says robot"; }
  const Phrase *phrases(int &n) const override {
    n = sizeof(SIMON_PHRASES) / sizeof(SIMON_PHRASES[0]);
    return SIMON_PHRASES;
  }
  void on(const Event &e) override {
    if (e.kind == HEARD) {
      if (state_ != OFF && e.id != P_STOP && e.id != P_NIGHT) return;  // shouting during a game doesn't restart it
      switch (e.id) {
        case P_HELLO: play(siHello); break;
        case P_PLAY: startGame(); break;
        case P_RULES: body()->clip(RULES); break;
        case P_DANCE: play(siDance); break;
        case P_WAVE: play(siWave); break;
        case P_STOP: state_ = OFF; stopAct(); body()->hush(); homeAll(500); body()->clip(DONE); break;
        case P_NIGHT: state_ = OFF; sleep(); break;
      }
    } else if (e.kind == TOUCHED) {
      if (state_ == OFF) startGame();
    } else if (e.kind == WOKE) {
      play(siHello);
    } else if (e.kind == SLEPT) {
      state_ = OFF;
      homeAll(900);
      body()->clip(BYE);
    } else if (e.kind == SPOKE) {
      if (state_ == INTRO) next();
      else if (state_ == CALL) {
        state_ = WATCH;
        time_ = 0;
        most_ = 0;
        moving_ = 0;
        if (says_) body()->sound(BEEP_UP);
      } else if (state_ == JUDGE) next();
    }
  }
  void every(float dt) override {
    if (state_ == OFF) return;
    time_ += dt;
    if (state_ != WATCH) return;
    int seen = body()->extra(SEE_MOTION);
    if (time_ > 0.9f) {  // the first moment doesn't count: everybody is still finishing the last move
      if (seen > most_) most_ = seen;
      if (seen > MOVED) moving_ += dt;
    }
    if (says_ && moving_ > 0.8f) judge(true);
    else if (!says_ && moving_ > 0.35f) judge(false);
    else if (time_ > (says_ ? 6.0f : 4.0f)) judge(!says_);
  }
  void idle() override {
    if (state_ != OFF) return;
    static const Act *const some[] = {&siLook, &siBeep, &siTilt, &siLook};
    playOne(some, 4);
  }
  int MOVED = 12;  // percent of the picture that has to change
  bool playing() const { return state_ != OFF; }
  int score() const { return score_; }

 private:
  enum State { OFF, INTRO, CALL, WATCH, JUDGE };
  void startGame() {
    stopAct();
    round_ = score_ = 0;
    if (body()->extra(SEE_READY) && body()->extra(SEE_LIGHT) < 12) {
      body()->clip(DARK);
      return;
    }
    state_ = INTRO;
    play(siCheer);
    body()->clip(STEP);
    body()->clip(RULES);
  }
  void next() {
    if (round_ >= ROUNDS) {
      state_ = OFF;
      if (score_ >= ROUNDS - 1) play(siChamp); else body()->clip(DONE);
      return;
    }
    round_++;
    static const Act *const show[] = {&siArms, &siJump, &siDance, &siWiggle, &siBird, &siTurn};
    int m;
    do m = chance(6); while (m == last_);
    last_ = m;
    says_ = round_ == 1 || chance(3) != 0;  // one in three is a trick
    state_ = CALL;
    body()->clip((says_ ? S_ARMS : N_ARMS) + m);
    play(*show[m]);  // the robot always does the move itself: that is the tricky part
  }
  void judge(bool good) {
    state_ = JUDGE;
    if (good) {
      score_++;
      play(siCheer);
      body()->clip(says_ ? YES1 + chance(2) : STILL1 + chance(2));
    } else if (says_) {
      body()->clip(MORE);
    } else {
      play(siCaught);
      body()->clip(CAUGHT);
    }
  }
  State state_ = OFF;
  int round_ = 0, score_ = 0, last_ = -1, most_ = 0;
  bool says_ = true;
  float time_ = 0, moving_ = 0;
};
#define KT_TOY Simon
