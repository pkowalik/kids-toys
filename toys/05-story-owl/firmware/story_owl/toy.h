// Story owl: tells stories, and the child decides what happens next.
#pragma once
#include "clips.h"
#include "kt_core.h"
using namespace kt;

enum OwlJoint { TURN, LIDS, WINGS };
//                               name        plug lo   hi  home speed sign mid holds
static const Joint OWL_JOINTS[] = {{"head_turn", 0, -80, 80, 0, 170, 1, 0, false},
                                   {"eyelids", 1, 0, 80, 0, 420, 1, 40, false},
                                   {"wings", 2, 0, 40, 0, 240, 1, 20, false}};

enum OwlPhrase { P_HELLO, P_STORY, P_FOREST, P_SEA, P_LOOK, P_HIDE, P_HELP, P_SING, P_YES, P_NO, P_FACT, P_FLY, P_NIGHT, P_STOP };
static const Phrase OWL_PHRASES[] = {{P_HELLO, "hello owl"},        {P_STORY, "tell me a story"}, {P_STORY, "another story"}, {P_FOREST, "the forest"}, {P_FOREST, "go to the forest"},
                                     {P_SEA, "the sea"},            {P_SEA, "go to the sea"},     {P_LOOK, "look inside"},    {P_LOOK, "look down"},    {P_LOOK, "i look"},
                                     {P_HIDE, "hide"},              {P_HIDE, "i want to hide"},   {P_HELP, "help him"},       {P_HELP, "help her"},     {P_HELP, "i help"},
                                     {P_SING, "sing"},              {P_SING, "sing a song"},      {P_YES, "yes please"},      {P_NO, "no thank you"},   {P_FACT, "tell me about owls"},
                                     {P_FLY, "flap your wings"},    {P_NIGHT, "good night owl"},  {P_STOP, "stop the story"}};

// The story is a little map: at each place the owl says something, then waits for one of two answers.
struct Page {
  int says, answerA, goA, answerB, goB;
};
enum { ASK, FOREST, FOREST_LOOK, FOREST_HIDE, FOREST_HELP, FOREST_SING, SEA, SEA_LOOK, SEA_HIDE, SEA_HELP, SEA_SING, MORE, NOWHERE = -1 };
static const Page STORY[] = {{WHICH, P_FOREST, FOREST, P_SEA, SEA},
                             {F_START, P_LOOK, FOREST_LOOK, P_HIDE, FOREST_HIDE},
                             {F_LOOK, P_HELP, FOREST_HELP, P_SING, FOREST_SING},
                             {F_HIDE, P_HELP, FOREST_HELP, P_SING, FOREST_SING},
                             {F_HELP, -1, MORE, -1, MORE},
                             {F_SING, -1, MORE, -1, MORE},
                             {S_START, P_LOOK, SEA_LOOK, P_HIDE, SEA_HIDE},
                             {S_LOOK, P_HELP, SEA_HELP, P_SING, SEA_SING},
                             {S_HIDE, P_HELP, SEA_HELP, P_SING, SEA_SING},
                             {S_HELP, -1, MORE, -1, MORE},
                             {S_SING, -1, MORE, -1, MORE},
                             {AGAIN, P_YES, ASK, P_NO, NOWHERE}};

KT_ACT(owBlink, "blink", mv(0, LIDS, 80, 160), mv(220, LIDS, 0, 200))
KT_ACT(owHello, "hello", snd(0, HOOT), mv(0, TURN, 30, 400), mv(500, LIDS, 80, 160), mv(700, LIDS, 0, 160), mv(900, TURN, 0, 400), mv(900, WINGS, 40, 250), mv(1300, WINGS, 0, 300), say(1500, HELLO))
KT_ACT(owLook, "look around", mv(0, TURN, 75, 900), mv(1300, LIDS, 80, 150), mv(1500, LIDS, 0, 150), mv(1900, TURN, -75, 1500), mv(3800, TURN, 0, 900))
KT_ACT(owFluff, "fluff", snd(0, FLUTTER), mv(0, WINGS, 25, 120), mv(150, WINGS, 5, 120), mv(300, WINGS, 25, 120), mv(450, WINGS, 5, 120), mv(600, WINGS, 25, 120), mv(800, WINGS, 0, 200))
KT_ACT(owFly, "fly", snd(0, FLUTTER), mv(0, WINGS, 40, 180), mv(220, WINGS, 0, 180), mv(440, WINGS, 40, 180), mv(660, WINGS, 0, 180), mv(880, WINGS, 40, 180), mv(1100, WINGS, 0, 250), snd(1200, HOOT))
KT_ACT(owPet, "petted", mv(0, LIDS, 60, 500), snd(0, HOOT), mv(0, TURN, 15, 500), lit(0, 0xFA5, 2500), mv(1800, LIDS, 0, 500), mv(1800, TURN, 0, 500))
KT_ACT(owWide, "surprised", mv(0, LIDS, 0, 80), mv(0, WINGS, 35, 150), snd(0, HOOT), mv(200, TURN, 50, 300), mv(900, TURN, -50, 500), mv(1700, TURN, 0, 400), mv(1700, WINGS, 0, 400))
KT_ACT(owHoot, "hoot", snd(0, HOOT), mv(0, WINGS, 12, 200), mv(700, WINGS, 0, 300))

class Owl : public Toy {
 public:
  Owl() : Toy(OWL_JOINTS, 3) { quietAfter = 7; }
  const char *name() const override { return "Story owl"; }
  const Phrase *phrases(int &n) const override {
    n = sizeof(OWL_PHRASES) / sizeof(OWL_PHRASES[0]);
    return OWL_PHRASES;
  }
  void on(const Event &e) override {
    if (e.kind == HEARD) heard(e.id);
    else if (e.kind == TOUCHED) {
      // Touching works too: in a story the left wing is the first answer and the right wing the second.
      if (page_ >= 0 && STORY[page_].answerA >= 0) go(e.id == 0 ? STORY[page_].goA : STORY[page_].goB);
      else if (page_ < 0) play(owPet);
    } else if (e.kind == LOUD) {
      if (page_ < 0 && !busy()) play(owWide);
    } else if (e.kind == WOKE) play(owHello);
    else if (e.kind == SLEPT) {
      page_ = NOWHERE;
      body()->clip(BYE);
      moveTo(LIDS, 80, 1500);
      moveTo(TURN, 0, 1200);
      moveTo(WINGS, 0, 800);
    } else if (e.kind == SPOKE && page_ >= 0) {
      waited_ = 0;
      if (STORY[page_].answerA < 0) go(STORY[page_].goA);
    }
  }
  void every(float dt) override {
    if (page_ < 0) return;
    if (body()->talking()) {  // looks from side to side and blinks while it tells
      sway_ += dt;
      if (sway_ > 2.2f) {
        sway_ = 0;
        moveTo(TURN, (float)(chance(90) - 45), 900);
        if (chance(3) == 0) blinkIn_ = 0.25f;
      }
      if (blinkIn_ > 0 && (blinkIn_ -= dt) <= 0) {
        bool shut = at(LIDS) > 40;
        moveTo(LIDS, shut ? 0 : 80, 150);
        if (!shut) blinkIn_ = 0.2f;
      }
    } else {
      waited_ += dt;
      if (waited_ > 12) {
        waited_ = 0;
        if (++nudges_ > 2) page_ = NOWHERE;
        else body()->clip(CHOOSE);
      }
    }
  }
  void idle() override {
    if (page_ >= 0) return;
    static const Act *const some[] = {&owBlink, &owLook, &owFluff, &owHoot, &owBlink};
    playOne(some, 5);
  }
  int page() const { return page_; }

 private:
  void heard(int id) {
    if (id == P_NIGHT) return sleep();
    if (id == P_STOP) { page_ = NOWHERE; return play(owBlink); }
    if (page_ >= 0) {
      const Page &p = STORY[page_];
      if (id == p.answerA) return go(p.goA);
      if (id == p.answerB) return go(p.goB);
      if (id == P_STORY) return go(ASK);
      body()->clip(PARDON);
      return;
    }
    if (id == P_STORY || id == P_YES) go(ASK);
    else if (id == P_FACT) body()->clip(FACT1 + fact_++ % 3);
    else if (id == P_FLY) play(owFly);
    else if (id == P_HELLO) play(owHello);
    else if (id == P_FOREST) go(FOREST);
    else if (id == P_SEA) go(SEA);
    else play(owBlink);
  }
  void go(int page) {
    stopAct();
    page_ = page;
    nudges_ = 0;
    waited_ = 0;
    moveTo(LIDS, 0, 200);
    if (page < 0) { play(owPet); return; }
    body()->hush();
    body()->clip(STORY[page].says);
    glow(page >= SEA && page <= SEA_SING ? 0x38F : 0x5C4, 6000);
  }
  int page_ = NOWHERE, nudges_ = 0, fact_ = 0;
  float waited_ = 0, sway_ = 0, blinkIn_ = 0;
};
#define KT_TOY Owl
