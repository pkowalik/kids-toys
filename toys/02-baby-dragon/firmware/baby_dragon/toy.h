// Baby dragon: chirps inside its egg, hatches, purrs when it is petted and blows pretend fire.
#pragma once
#include "clips.h"
#include "kt_core.h"
using namespace kt;

enum DragonJoint { NOD, TURN, WINGS };
//                                  name        plug lo   hi  home speed sign mid holds
static const Joint DRAGON_JOINTS[] = {{"head_nod", 0, -20, 25, 0, 140, 1, 0, false},
                                      {"head_turn", 1, -30, 30, 0, 160, 1, 0, false},
                                      {"wings", 2, 0, 35, 0, 260, 1, 18, false}};

enum DragonPhrase { P_HELLO, P_HATCH, P_FIRE, P_FLY, P_ROAR, P_GOOD, P_HUNGRY, P_DANCE, P_NIGHT, P_NO };
static const Phrase DRAGON_PHRASES[] = {{P_HELLO, "hello dragon"},   {P_HELLO, "hi baby dragon"}, {P_HATCH, "time to hatch"}, {P_HATCH, "come out dragon"},
                                        {P_FIRE, "breathe fire"},    {P_FIRE, "blow some fire"},  {P_FLY, "fly dragon"},      {P_FLY, "flap your wings"},
                                        {P_ROAR, "can you roar"},    {P_ROAR, "roar dragon"},     {P_GOOD, "good dragon"},    {P_GOOD, "i love you"},
                                        {P_HUNGRY, "are you hungry"}, {P_DANCE, "dance dragon"},  {P_NIGHT, "good night dragon"}, {P_NO, "no dragon"}};

KT_ACT(drHatch, "hatch", snd(0, CHIRP), mv(0, TURN, 18, 180), mv(250, TURN, -18, 200), mv(550, TURN, 12, 180), mv(800, TURN, 0, 200), lit(900, 0xFA4, 2500), mv(1100, NOD, -20, 700),
       mv(1500, WINGS, 35, 300), snd(1700, CHIRP), mv(2300, WINGS, 0, 500), mv(2600, NOD, 0, 500), say(2900, NAME))
// Nothing tells the dragon whether the shell is on. So after waking up it stays "in the egg": tiny moves only,
// until somebody touches it, which is only possible with the shell off, or says that it's time to hatch.
KT_ACT(drInside, "in the egg", snd(0, CHIRP), mv(0, TURN, 10, 200), mv(250, TURN, -10, 250), mv(550, TURN, 8, 200), mv(800, TURN, 0, 200), lit(0, 0xFA4, 2000))
KT_ACT(drKnock, "about to hatch", snd(0, CHIRP), mv(0, TURN, 12, 150), mv(200, TURN, -12, 200), mv(450, TURN, 12, 200), mv(700, TURN, 0, 150), lit(0, 0xFA4, 4500), snd(1500, CHIRP), mv(1500, TURN, 12, 150), mv(1700, TURN, -12, 200),
       mv(1950, TURN, 0, 200), snd(3200, CHIRP), mv(3200, NOD, -6, 200), mv(3500, NOD, 0, 200), then(5500, 1))
KT_ACT(drHello, "hello", snd(0, CHIRP), mv(0, NOD, -14, 250), mv(350, TURN, 20, 300), mv(750, TURN, -20, 450), mv(1300, TURN, 0, 300), mv(1300, NOD, 0, 300))
KT_ACT(drFire, "pretend fire", mv(0, NOD, -20, 700), snd(0, PUFF), lit(500, 0xF50, 2600), mv(900, NOD, 14, 250), snd(1000, PUFF), mv(1200, TURN, 22, 500), mv(1900, TURN, -22, 700),
       lit(2300, 0xF80, 1600), mv(2800, TURN, 0, 400), mv(2800, NOD, 0, 500), snd(3100, GIGGLE))
KT_ACT(drFly, "flap", snd(0, FLUTTER), mv(0, NOD, -16, 300), mv(0, WINGS, 35, 160), mv(200, WINGS, 5, 160), mv(400, WINGS, 35, 160), mv(600, WINGS, 5, 160), mv(800, WINGS, 35, 160),
       mv(1000, WINGS, 5, 160), mv(1200, WINGS, 35, 160), mv(1500, WINGS, 0, 500), mv(1500, NOD, 0, 400), snd(1600, CHIRP))
KT_ACT(drRoar, "tiny roar", mv(0, NOD, -20, 400), mv(200, WINGS, 35, 300), snd(500, ROAR), lit(500, 0xF60, 1800), mv(600, NOD, 6, 300), mv(2000, WINGS, 0, 400), mv(2100, NOD, 0, 300), snd(2200, GIGGLE))
KT_ACT(drPurr, "purr", snd(0, PURR), lit(0, 0xF62, 3200), mv(0, NOD, 12, 500), mv(300, TURN, 14, 600), mv(1200, TURN, 24, 500), mv(2000, TURN, 14, 500), mv(3000, TURN, 0, 500), mv(3000, NOD, 0, 500))
KT_ACT(drMunch, "hungry", mv(0, NOD, -10, 200), snd(0, CHIRP), mv(300, NOD, 10, 200), mv(600, NOD, -10, 200), snd(900, MUNCH), mv(900, NOD, 14, 150), mv(1200, NOD, 4, 150), mv(1500, NOD, 14, 150),
       mv(1800, NOD, 0, 300), snd(2000, BEEP_UP))
KT_ACT(drDance, "dance", snd(0, FANFARE), lit(0, 0xF8F, 3500), mv(0, TURN, 25, 250), mv(0, WINGS, 25, 250), mv(350, TURN, -25, 350), mv(350, WINGS, 0, 250), mv(800, TURN, 25, 350), mv(800, WINGS, 25, 250),
       mv(1250, TURN, -25, 350), mv(1250, WINGS, 0, 250), snd(1300, FANFARE), mv(1700, TURN, 25, 350), mv(1700, NOD, -15, 250), mv(2150, TURN, -25, 350), mv(2600, TURN, 0, 300), mv(2600, NOD, 0, 300))
KT_ACT(drShy, "startled", mv(0, NOD, 25, 150), mv(0, WINGS, 30, 150), snd(0, YIP), mv(1400, NOD, 8, 600), mv(1400, TURN, 30, 600), mv(2300, TURN, -30, 700), mv(3100, WINGS, 0, 600), mv(3200, TURN, 0, 400), mv(3200, NOD, 0, 400))
KT_ACT(drSorry, "sorry", mv(0, NOD, 22, 700), snd(200, WHINE), mv(1800, NOD, 0, 700))
KT_ACT(drLook, "look around", mv(0, TURN, 28, 700), snd(900, SNIFF), mv(1300, TURN, -28, 900), mv(2500, TURN, 0, 600))
KT_ACT(drPeep, "peep", snd(0, CHIRP), mv(0, NOD, -8, 200), mv(300, NOD, 0, 200))
KT_ACT(drStretch, "stretch", mv(0, WINGS, 35, 900), mv(0, NOD, -20, 900), snd(200, YAWN), mv(1700, WINGS, 0, 700), mv(1700, NOD, 0, 700))

class Dragon : public Toy {
 public:
  Dragon() : Toy(DRAGON_JOINTS, 3) {}
  const char *name() const override { return "Baby dragon"; }
  const Phrase *phrases(int &n) const override {
    n = sizeof(DRAGON_PHRASES) / sizeof(DRAGON_PHRASES[0]);
    return DRAGON_PHRASES;
  }
  void on(const Event &e) override {
    if (e.kind == WOKE) {
      inEgg_ = true;
      play(drInside);
      return;
    }
    if (inEgg_ && e.kind != SLEPT && e.kind != SPOKE) {
      if (e.kind == TOUCHED) doIt(1);
      else if (e.kind == HEARD && e.id == P_HATCH) play(drKnock);
      else if (e.kind == HEARD && e.id == P_NIGHT) sleep();
      else if (e.kind == HEARD || !busy()) play(drInside);
      return;
    }
    if (e.kind == HEARD) {
      static const Act *const reply[] = {&drHello, &drHatch, &drFire, &drFly, &drRoar, &drPurr, &drMunch, &drDance, nullptr, &drSorry};
      if (e.id == P_NIGHT) sleep(); else play(*reply[e.id]);
    } else if (e.kind == TOUCHED) {
      play(e.id == 0 ? drPurr : drHello);
    } else if (e.kind == LOUD) {
      if (!busy()) play(drShy);
    } else if (e.kind == SLEPT) {
      body()->sound(YAWN);
      moveTo(NOD, inEgg_ ? 0 : 20, 1800);
      moveTo(TURN, 0, 900);
      moveTo(WINGS, 0, 900);
    }
  }
  void doIt(int code) override {
    if (code != 1) return;
    inEgg_ = false;
    play(drHatch);
  }
  void idle() override {
    if (inEgg_) return play(drInside);
    static const Act *const some[] = {&drLook, &drPeep, &drStretch, &drLook};
    playOne(some, 4);
  }

 private:
  bool inEgg_ = true;
};
#define KT_TOY Dragon
