// The part of every toy that is the same: joints, moves, moods and events.
// It knows nothing about the hardware, so the same code runs on a computer in the tests.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>

namespace kt {

// One motor. Angles are in degrees, measured the way the 3D model does.
struct Joint {
  const char *name;
  uint8_t channel;    // plug on the servo board, 0 to 15
  float lo, hi;       // the toy never goes past these
  float home;         // how it stands when nothing happens
  float speed;        // fastest move, degrees a second
  float sign;         // +1 or -1: which way the motor faces
  float mid;          // angle at which the motor is in the middle of its travel
  bool holds;         // true: carries weight (legs), so all of these stay on together while any of them moves
                      // and for a few seconds after. false: rests after each move
};

enum StepKind : uint8_t { MOVE, SOUND, CLIP, LIGHT, DO };
// One step of a reaction. "at" is in milliseconds after the reaction starts.
struct Step {
  uint16_t at;
  StepKind kind;
  int16_t a;      // MOVE: joint   SOUND/CLIP: which one   LIGHT: 0xRGB   DO: the toy's own code
  float b;        // MOVE: angle   LIGHT: glow time in ms
  uint16_t over;  // MOVE: take this many ms
};
// Short ways to write a step.
constexpr Step mv(int at, int joint, float angle, int over) { return {(uint16_t)at, MOVE, (int16_t)joint, angle, (uint16_t)over}; }
constexpr Step snd(int at, int sound) { return {(uint16_t)at, SOUND, (int16_t)sound, 0, 0}; }
constexpr Step say(int at, int clip) { return {(uint16_t)at, CLIP, (int16_t)clip, 0, 0}; }
constexpr Step lit(int at, int rgb, int ms) { return {(uint16_t)at, LIGHT, (int16_t)rgb, (float)ms, 0}; }
constexpr Step then(int at, int code) { return {(uint16_t)at, DO, (int16_t)code, 0, 0}; }
struct Act {
  const char *name;
  const Step *steps;
  uint8_t count;
};
#define KT_ACT(id, title, ...)                 \
  static const kt::Step id##_steps[] = {__VA_ARGS__}; \
  static const kt::Act id = {title, id##_steps, sizeof(id##_steps) / sizeof(kt::Step)};

// What the toy listens for. Several phrases can share one id.
struct Phrase {
  int id;
  const char *words;
};

enum EventKind : uint8_t { HEARD, TOUCHED, LET_GO, LOUD, LIFTED, PUT_DOWN, BORED, WOKE, SLEPT, SPOKE, SEEN };
struct Event {
  EventKind kind;
  int id;  // HEARD: phrase id   TOUCHED: pad   SPOKE: clip that just ended   SEEN: what
};

// What the hardware (or the pretend toy on a computer) has to do.
class Body {
 public:
  virtual ~Body() {}
  virtual void servo(int channel, float microseconds) = 0;  // 0 turns the motor off
  virtual void sound(int id) = 0;
  virtual void clip(int id) = 0;
  virtual void hush() = 0;
  virtual bool talking() = 0;
  virtual void light(uint8_t r, uint8_t g, uint8_t b) = 0;
  virtual void listenTo(bool on) { (void)on; }
  virtual void record(int ms) { (void)ms; }          // parrot: keep a few seconds in memory
  virtual void playBack(float pitch) { (void)pitch; }  // and say them back, then forget them
  virtual bool feelsLift() { return true; }          // false: no motion board found
  virtual int extra(int what) { (void)what; return 0; }  // toy's own sensors
};

class Toy {
 public:
  static const int MAX_JOINTS = 16;
  Toy(const Joint *joints, int n) : joints_(joints), n_(n) {}
  virtual ~Toy() {}

  // Each toy fills these in.
  virtual const char *name() const = 0;
  virtual const Phrase *phrases(int &count) const = 0;
  virtual void on(const Event &e) = 0;
  virtual void idle() {}               // called now and then while nothing happens
  virtual void every(float dt) { (void)dt; }  // called 50 times a second
  virtual void doIt(int code) { (void)code; }
  virtual float tipAngle() const { return 35; }                   // tilted further than this: somebody picked it up
  virtual bool movesInHand(int joint) const { (void)joint; return false; }  // everything else stays off while it is held
  virtual bool isWheel(int joint) const { (void)joint; return false; }

  void begin(Body *body, uint32_t seed);
  void tick(float dt);
  void tell(const Event &e);
  void feel(float x, float y, float z);  // from the motion board, 50 times a second, 1 = gravity

  // For the toys' own code
  void play(const Act &act);
  void playOne(const Act *const *acts, int n);
  void stopAct();
  bool busy() const { return act_ != nullptr; }
  void moveTo(int joint, float angle, float ms);
  void setNow(int joint, float angle);  // walking: a new angle every tick, still speed limited
  void glow(int rgb, float ms);
  float at(int joint) const { return pos_[joint]; }
  float target(int joint) const { return goal_[joint]; }
  int joints() const { return n_; }
  const Joint &joint(int i) const { return joints_[i]; }
  bool asleep() const { return asleep_; }
  float now() const { return clock_; }
  int chance(int n);  // 0 to n-1
  void sleep();
  void wake();
  void trim(int joint, float degrees) { trim_[joint] = degrees; }
  void battery(float volts);
  bool held() const { return held_; }
  bool resting() const;  // no motor is on
  bool tired() const { return tired_; }
  Body *body() { return body_; }
  void homeAll(float ms);

  float quietAfter = 6;      // seconds between little idle moves
  float sleepAfter = 300;    // falls asleep when nobody has played for this long
  static constexpr float LEGS_OFF_AFTER = 4;  // standing on straight legs needs no power, and a jammed motor gets hot
  static constexpr float REST_AFTER = 0.6f;  // a motor that isn't needed switches off after this

 protected:
  void send(int joint);
  void hold(bool on);
  const Joint *joints_;
  int n_;
  Body *body_ = nullptr;
  float pos_[MAX_JOINTS] = {}, goal_[MAX_JOINTS] = {}, rate_[MAX_JOINTS] = {}, trim_[MAX_JOINTS] = {}, still_[MAX_JOINTS] = {};
  bool live_[MAX_JOINTS] = {};
  const Act *act_ = nullptr;
  float actTime_ = 0;
  int next_ = 0;
  float clock_ = 0, since_ = 0, idleIn_ = 0;
  float glowLeft_ = 0, glowLen_ = 1;
  int glowRgb_ = 0;
  bool asleep_ = false, tired_ = false, wasTalking_ = false;
  float lowFor_ = 0, legs_ = 0;
  bool held_ = false, knows_ = false;  // in somebody's hands; has learned which way is up
  float up_[3] = {}, now_[3] = {}, slow_[3] = {}, calm_ = 0, tilt_ = 0, shake_ = 0;
  uint32_t rnd_ = 1;
};

// Sounds, made from scratch by kt_synth.cpp, so there is nothing to download.
enum Sound : int {
  NEIGH, NICKER, SNORT, MUNCH, HOOF, PURR, CHIRP, SNIFF, PUFF, BARK, YIP, WHINE, PANT, ROAR, GRUNT, STOMP, HOOT, FLUTTER, SQUAWK, WHISTLE,
  BEEP_UP, BEEP_DOWN, TICK, FANFARE, BUZZ, BREATH, LULLABY, CLICKS, BUBBLES, WARMER, COLDER, FOUND, YAWN, SNORE, GIGGLE, SOUNDS
};
const int RATE = 16000;
// Fills "out" with the sound and returns how many samples it has. With out = nullptr it only counts.
int synth(int sound, int16_t *out, int max);
const char *soundName(int sound);
// Loudness limit for small ears: every sample goes through this just before the speaker.
int16_t gentle(int32_t sample);
// Speech clips are IMA ADPCM, 16 kHz, 4 bits a sample.
struct Clip {
  const uint8_t *data;
  uint32_t bytes;
  const char *words;
};
struct Adpcm {
  int predictor = 0, index = 0;
  int16_t next(uint8_t nibble);
};

}  // namespace kt
