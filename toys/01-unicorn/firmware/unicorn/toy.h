// Unicorn that behaves like a horse: walks, trots, paws the ground, munches, startles, and loves being petted.
#pragma once
#include "kt_core.h"
using namespace kt;

static const Clip CLIPS[] = {{nullptr, 0, ""}};  // no words, only horse sounds

enum UniJoint { HIP_FL, KNEE_FL, HIP_FR, KNEE_FR, HIP_BL, KNEE_BL, HIP_BR, KNEE_BR, NOD, TURN, EARS, TAIL };
// Legs: 0 is straight, and that is how it rests: straight legs carry the toy with the motors off.
// In this program + always swings a foot forward, on both sides;
// The narrow hip limits keep the gaps around the legs from closing on a finger. "sign" turns that into the way each motor really faces.
//                                 name      plug lo   hi  home speed sign mid holds
static const Joint UNI_JOINTS[] = {{"hip_fl", 0, -20, 20, 0, 300, 1, 0, true},    {"knee_fl", 1, -48, 10, 0, 360, 1, -26, true},
                                   {"hip_fr", 2, -20, 20, 0, 300, -1, 0, true},   {"knee_fr", 3, -48, 10, 0, 360, -1, -26, true},
                                   {"hip_bl", 4, -20, 20, 0, 300, 1, 0, true},   {"knee_bl", 5, -10, 48, 0, 360, 1, 26, true},
                                   {"hip_br", 6, -20, 20, 0, 300, -1, 0, true},  {"knee_br", 7, -10, 48, 0, 360, -1, 26, true},
                                   {"nod", 8, -15, 40, 0, 150, 1, 10, false},      {"turn", 9, -40, 40, 0, 150, 1, 0, false},
                                   {"ears", 10, -30, 30, 0, 320, 1, 0, false},     {"tail", 11, -22, 22, 0, 320, 1, 0, false}};

enum UniPhrase { P_HELLO, P_WALK, P_TROT, P_WHOA, P_HUNGRY, P_CARROT, P_GOOD, P_PAW, P_BOW, P_DANCE, P_NEIGH, P_NIGHT };
static const Phrase UNI_PHRASES[] = {{P_HELLO, "hello unicorn"},   {P_WALK, "walk on"},        {P_WALK, "walk unicorn"},      {P_TROT, "trot unicorn"},  {P_TROT, "go faster"},
                                     {P_WHOA, "whoa"},             {P_WHOA, "whoa unicorn"},   {P_WHOA, "stop unicorn"},      {P_HUNGRY, "are you hungry"}, {P_CARROT, "have a carrot"},
                                     {P_GOOD, "good unicorn"},     {P_GOOD, "i love you"},     {P_PAW, "paw the ground"},     {P_BOW, "take a bow"},     {P_DANCE, "dance unicorn"},
                                     {P_NEIGH, "what do you say"}, {P_NIGHT, "good night unicorn"}};

#define LEG(t, h, k, a, b, ms) mv(t, h, a, ms), mv(t, k, b, ms)
#define STAND(t, ms) LEG(t, HIP_FL, KNEE_FL, 13, -26, ms), LEG(t, HIP_FR, KNEE_FR, 13, -26, ms), LEG(t, HIP_BL, KNEE_BL, -13, 26, ms), LEG(t, HIP_BR, KNEE_BR, -13, 26, ms)
KT_ACT(unHello, "hello", snd(0, NEIGH), mv(0, NOD, -15, 300), mv(0, EARS, 25, 150), mv(500, TURN, 18, 350), mv(1000, TURN, -12, 450), mv(1600, NOD, 8, 250), mv(1900, NOD, -8, 200), mv(2200, NOD, 0, 250), mv(2200, TURN, 0, 300), mv(2200, EARS, 0, 300))
KT_ACT(unNicker, "nicker", snd(0, NICKER), mv(0, EARS, 22, 150), mv(0, NOD, 6, 200), mv(300, NOD, -4, 200), mv(600, NOD, 6, 200), mv(900, NOD, 0, 250), mv(1200, EARS, 0, 300))
KT_ACT(unPet, "petted", snd(0, NICKER), lit(0, 0xF7C, 3200), mv(0, TURN, 26, 500), mv(0, NOD, 10, 500), mv(200, EARS, -22, 300), mv(500, TAIL, 22, 250), mv(800, TAIL, -22, 400), mv(1300, TAIL, 22, 400), mv(1800, TAIL, 0, 250), snd(1600, SNORT), mv(2600, TURN, 0, 500),
       mv(2600, NOD, 0, 500), mv(2600, EARS, 0, 300))
KT_ACT(unHungry, "hungry", snd(0, NICKER), mv(0, NOD, 14, 200), mv(250, NOD, -10, 200), mv(500, NOD, 14, 200), mv(750, NOD, -10, 200), mv(1000, NOD, 0, 200), LEG(1200, HIP_FR, KNEE_FR, 20, -48, 250), LEG(1500, HIP_FR, KNEE_FR, 6, -32, 250), snd(1650, HOOF),
       LEG(1800, HIP_FR, KNEE_FR, 20, -48, 250), LEG(2100, HIP_FR, KNEE_FR, 6, -32, 250), snd(2250, HOOF), STAND(2500, 300))
KT_ACT(unMunch, "eats a carrot", snd(0, SNIFF), mv(0, NOD, 26, 600), mv(0, EARS, 20, 200), snd(800, MUNCH), mv(900, NOD, 20, 140), mv(1100, NOD, 26, 140), mv(1300, NOD, 20, 140), mv(1500, NOD, 26, 140), snd(1900, MUNCH), mv(2000, NOD, 20, 140), mv(2200, NOD, 26, 140),
       mv(2700, NOD, -8, 400), snd(2900, NICKER), lit(2900, 0xFA5, 2000), mv(3500, NOD, 0, 300), mv(3500, EARS, 0, 300))
KT_ACT(unPaw, "paws the ground", LEG(0, HIP_FR, KNEE_FR, 20, -48, 250), LEG(300, HIP_FR, KNEE_FR, 6, -32, 250), snd(450, HOOF), LEG(600, HIP_FR, KNEE_FR, 20, -48, 250), LEG(900, HIP_FR, KNEE_FR, 6, -32, 250), snd(1050, HOOF), LEG(1200, HIP_FR, KNEE_FR, 20, -48, 250),
       LEG(1500, HIP_FR, KNEE_FR, 6, -32, 250), snd(1650, HOOF), snd(1800, SNORT), STAND(1900, 300))
KT_ACT(unBow, "bow", LEG(0, HIP_FL, KNEE_FL, 20, -48, 900), LEG(0, HIP_FR, KNEE_FR, 20, -48, 900), mv(200, NOD, 30, 900), mv(900, TAIL, 22, 300), mv(1300, TAIL, -22, 400), mv(1800, TAIL, 0, 250), STAND(2400, 900), mv(2500, NOD, 0, 800), snd(3400, NICKER))
#define PRANCE(t) LEG(t, HIP_FL, KNEE_FL, 20, -46, 150), LEG(t, HIP_BR, KNEE_BR, -20, 46, 150), snd(t + 150, HOOF), LEG(t + 190, HIP_FL, KNEE_FL, 13, -26, 130), LEG(t + 190, HIP_BR, KNEE_BR, -13, 26, 130), LEG(t + 360, HIP_FR, KNEE_FR, 20, -46, 150), \
    LEG(t + 360, HIP_BL, KNEE_BL, -20, 46, 150), LEG(t + 550, HIP_FR, KNEE_FR, 13, -26, 130), LEG(t + 550, HIP_BL, KNEE_BL, -13, 26, 130)
KT_ACT(unDance, "dance", snd(0, FANFARE), lit(0, 0xC6F, 4500), PRANCE(0), mv(0, TURN, 25, 300), PRANCE(740), mv(740, TURN, -25, 500), PRANCE(1480), mv(1480, TURN, 25, 500), mv(1480, TAIL, 22, 200), PRANCE(2220), mv(2220, TURN, 0, 300), mv(2220, TAIL, 0, 200), STAND(3000, 250), snd(3200, NEIGH))
KT_ACT(unStartle, "startled", snd(0, SNORT), mv(0, NOD, -15, 120), mv(0, EARS, -30, 100), mv(0, TAIL, 22, 120), LEG(0, HIP_FL, KNEE_FL, 6, -30, 200), LEG(0, HIP_FR, KNEE_FR, 6, -30, 200), mv(900, TURN, 25, 500), mv(900, EARS, 25, 200), mv(1700, TURN, -25, 700), STAND(2300, 700), mv(2600, TURN, 0, 400),
       mv(2600, NOD, 0, 500), mv(2600, EARS, 0, 400), mv(2600, TAIL, 0, 300), snd(3000, SNORT))
KT_ACT(unGraze, "graze", mv(0, NOD, 38, 1200), mv(1300, TURN, 10, 500), snd(1400, MUNCH), mv(2200, TURN, -10, 700), snd(3000, MUNCH), mv(4200, NOD, 0, 1000), mv(4200, TURN, 0, 700))
KT_ACT(unSwish, "swish", mv(0, TAIL, 22, 250), mv(350, TAIL, -22, 450), mv(900, TAIL, 0, 300))
KT_ACT(unEars, "flick ears", mv(0, EARS, 28, 100), mv(180, EARS, -10, 150), mv(400, EARS, 0, 150))
KT_ACT(unLook, "look around", mv(0, TURN, 32, 700), mv(0, EARS, 22, 200), mv(1200, TURN, -32, 1100), mv(2700, TURN, 0, 600), mv(2700, EARS, 0, 300))
KT_ACT(unShake, "shake mane", snd(200, SNORT), mv(0, TURN, 14, 90), mv(130, TURN, -14, 170), mv(330, TURN, 14, 170), mv(530, TURN, -14, 170), mv(730, TURN, 0, 100))
KT_ACT(unHip, "rest a leg", LEG(0, HIP_BL, KNEE_BL, -18, 40, 500), mv(300, NOD, 12, 700), LEG(3000, HIP_BL, KNEE_BL, -13, 26, 500), mv(3000, NOD, 0, 500))

class Unicorn : public Toy {
 public:
  Unicorn() : Toy(UNI_JOINTS, 12) {}
  const char *name() const override { return "Unicorn"; }
  const Phrase *phrases(int &n) const override {
    n = sizeof(UNI_PHRASES) / sizeof(UNI_PHRASES[0]);
    return UNI_PHRASES;
  }
  void on(const Event &e) override {
    switch (e.kind) {
      case HEARD:
        if (going() && e.id != P_WALK && e.id != P_TROT) halt();
        switch (e.id) {
          case P_HELLO: play(unHello); break;
          case P_WALK: go(WALK, 8); break;
          case P_TROT: go(TROT, 6); break;
          case P_WHOA: play(unNicker); break;
          case P_HUNGRY: play(unHungry); break;
          case P_CARROT: play(unMunch); break;
          case P_GOOD: play(unPet); break;
          case P_PAW: play(unPaw); break;
          case P_BOW: play(unBow); break;
          case P_DANCE: play(unDance); break;
          case P_NEIGH: play(unHello); break;
          case P_NIGHT: sleep(); break;
        }
        break;
      case TOUCHED:
        if (going()) halt();
        play(e.id == 0 ? unSwish : unPet);  // 0: a pat on the back. 1: its neck is stroked
        break;
      case LOUD:
        if (!going()) play(unStartle);
        break;
      case LIFTED: halt(); break;
      case WOKE: play(unHello); break;
      case SLEPT:
        speed_ = 0;
        homeAll(700);
        moveTo(NOD, 30, 2200);
        moveTo(EARS, -20, 1500);
        body()->sound(SNORE);
        break;
      default: break;
    }
  }
  void idle() override {
    if (going()) return;
    static const Act *const some[] = {&unSwish, &unEars, &unLook, &unGraze, &unShake, &unHip, &unNicker, &unSwish};
    playOne(some, 8);
  }
  void every(float dt) override {
    if (!going()) {
      // The moves end with bent knees, ready for the next one. After a moment it stands up straight to rest.
      ready_ = busy() ? 0 : ready_ + dt;
      if (ready_ > 1.5f && ready_ - dt <= 1.5f)
        for (int j = HIP_FL; j <= KNEE_BR; j++) moveTo(j, 0, 500);
      return;
    }
    left_ -= dt;
    if (left_ <= 0) return halt();
    const Gait &g = *gait_;
    speed_ = fminf(1, speed_ + dt * 1.5f);  // sets off gently
    float before = phase_;
    phase_ = fmodf(phase_ + dt * g.steps, 1);
    // Diagonal legs go together, like a real trot. One pair is always on the ground.
    leg(HIP_FL, 1, phase_, g);
    leg(HIP_BR, -1, phase_, g);
    leg(HIP_FR, 1, fmodf(phase_ + 0.5f, 1), g);
    leg(HIP_BL, -1, fmodf(phase_ + 0.5f, 1), g);
    setNow(NOD, 4 * sinf(phase_ * 12.566f));
    setNow(TAIL, 14 * sinf(phase_ * 6.2832f));
    if ((phase_ < before || (before < 0.5f && phase_ >= 0.5f)) && !body()->talking()) body()->sound(HOOF);
  }
  bool going() const { return gait_ != nullptr; }

  struct Gait {
    float steps, stance, slide, lift;  // strides a second, share of the time on the ground, mm each way, degrees
  };
  Gait WALK = {1.6f, 0.60f, 8, 18}, TROT = {2.2f, 0.56f, 9, 18};
  void go(const Gait &g, float seconds) {
    stopAct();
    if (!gait_) speed_ = 0;
    gait_ = &g;
    left_ = seconds;
  }

 private:
  void leg(int hip, int bend, float p, const Gait &g) {
    float x, up = 0;
    if (p < g.stance) x = g.slide * (1 - 2 * p / g.stance);  // on the ground: the foot slides back under the body
    else {
      float u = (p - g.stance) / (1 - g.stance);
      x = -g.slide * cosf(3.14159f * u);
      up = sinf(3.14159f * u);
    }
    float l = g.lift * up * speed_;
    setNow(hip, bend * (13 + l / 2) + 0.516f * x * speed_);
    setNow(hip + 1, -bend * (26 + l));
  }
  void halt() {
    if (!gait_) return;
    gait_ = nullptr;
    speed_ = 0;
    homeAll(300);
  }
  const Gait *gait_ = nullptr;
  float left_ = 0, phase_ = 0, speed_ = 0, ready_ = 0;
};
#define KT_TOY Unicorn
