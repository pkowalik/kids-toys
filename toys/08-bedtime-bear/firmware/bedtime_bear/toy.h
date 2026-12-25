// Bedtime bear: breathes slowly, glows softly, sings, and tells three tiny stories.
#pragma once
#include "clips.h"
#include "kt_core.h"
using namespace kt;

enum BearJoint { BELLY, HEAD };
// The head stops at 12 degrees: that keeps the gap under the chin too wide to trap a finger.
//                                name     plug lo   hi  home speed sign mid holds
static const Joint BEAR_JOINTS[] = {{"belly", 0, 0, 40, 0, 60, 1, 20, false},
                                        {"head", 1, -8, 12, 0, 40, 1, 0, false}};

enum BearPhrase { P_HELLO, P_NIGHT, P_MORNING, P_BREATHE, P_HUG, P_SONG, P_STORY, P_SCARED, P_QUIET };
static const Phrase BEAR_PHRASES[] = {
    {P_HELLO, "hello bear"},        {P_HELLO, "hi teddy bear"},     {P_NIGHT, "good night bear"},     {P_NIGHT, "night night"},
    {P_MORNING, "good morning"},    {P_BREATHE, "breathe with me"}, {P_BREATHE, "i can not sleep"},   {P_HUG, "i love you"},
    {P_HUG, "give me a hug"},       {P_SONG, "sing a song"},        {P_SONG, "sing to me"},           {P_STORY, "tell me a story"},
    {P_STORY, "another story"},     {P_SCARED, "i am scared"},      {P_SCARED, "i had a bad dream"},  {P_QUIET, "be quiet"}};

KT_ACT(bearHello, "hello", lit(0, 0xF84, 2500), mv(0, HEAD, 11, 500), say(500, HELLO), mv(900, HEAD, 0, 700))
KT_ACT(bearMorning, "morning", lit(0, 0xFC6, 4000), snd(0, YAWN), mv(0, HEAD, -8, 900), mv(1500, HEAD, 0, 600), say(1600, MORNING))
KT_ACT(bearNight, "good night", lit(0, 0x830, 6000), say(0, NIGHT), mv(800, HEAD, 12, 3000), snd(3000, LULLABY), then(11000, 1))
KT_ACT(bearHug, "hug", lit(0, 0xF46, 3500), mv(0, HEAD, 12, 700), say(300, HUG), mv(900, BELLY, 24, 900), mv(2100, BELLY, 0, 900), mv(2600, HEAD, 0, 900))
KT_ACT(bearSong, "song", lit(0, 0x84A, 7000), snd(0, LULLABY), mv(200, HEAD, 10, 1500), mv(1900, HEAD, -4, 1500), mv(3600, HEAD, 10, 1500), mv(5300, HEAD, 0, 1500))
KT_ACT(bearScared, "comfort", lit(0, 0xF84, 9000), mv(0, HEAD, 11, 800), say(200, GROWNUP), then(5200, 2))
KT_ACT(bearYawn, "yawn", snd(0, YAWN), mv(0, HEAD, -8, 700), mv(1300, HEAD, 6, 700), mv(2200, HEAD, 0, 700))
KT_ACT(bearNod, "quiet nod", mv(0, HEAD, 11, 500), mv(700, HEAD, 0, 700))
#define BEAR_BREATH(t) say(t, IN), lit(t, 0xF84, 9000), mv(t, BELLY, 40, 4000), say(t + 4600, OUT), mv(t + 4600, BELLY, 0, 4600)
KT_ACT(bearBreathe, "breathe together", say(0, BREATHE), BEAR_BREATH(4500), BEAR_BREATH(14500), BEAR_BREATH(24500), say(34500, WELL))

class Bear : public Toy {
 public:
  Bear() : Toy(BEAR_JOINTS, 2) { quietAfter = 9; sleepAfter = 420; }
  const char *name() const override { return "Bedtime bear"; }
  const Phrase *phrases(int &n) const override {
    n = sizeof(BEAR_PHRASES) / sizeof(BEAR_PHRASES[0]);
    return BEAR_PHRASES;
  }
  void on(const Event &e) override {
    switch (e.kind) {
      case HEARD:
        switch (e.id) {
          case P_HELLO: play(bearHello); break;
          case P_NIGHT: play(bearNight); break;
          case P_MORNING: play(bearMorning); break;
          case P_BREATHE: play(bearBreathe); break;
          case P_HUG: play(bearHug); break;
          case P_SONG: play(bearSong); break;
          case P_SCARED: play(bearScared); break;
          case P_STORY: story(); break;
          case P_QUIET: moveTo(BELLY, 0, 1200); play(bearNod); break;
        }
        break;
      case TOUCHED: if (!busy()) play(bearHug); break;
      case WOKE: play(bearHello); break;
      case SLEPT: homeAll(2500); glow(0, 1); break;
      default: break;  // a loud noise never sets the bear off: it is for calming down
    }
  }
  void doIt(int code) override {
    if (code == 1) sleep();
    if (code == 2) play(bearBreathe);
  }
  void idle() override {
    if (chance(5) == 0) play(bearYawn);
    else {  // one quiet breath
      moveTo(BELLY, 26, 2600);
      out_ = 3.0f;
    }
  }
  void every(float dt) override {
    if (out_ > 0 && (out_ -= dt) <= 0) moveTo(BELLY, 0, 3200);
  }

 private:
  void story() {
    static const ClipId all[] = {STORY1, STORY2, STORY3};
    stopAct();
    body()->hush();
    glow(0x864, 16000);
    moveTo(HEAD, 8, 900);
    body()->clip(all[which_++ % 3]);
  }
  int which_ = 0;
  float out_ = 0;
};
#define KT_TOY Bear
