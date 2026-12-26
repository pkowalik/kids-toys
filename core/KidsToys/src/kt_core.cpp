#include "kt_core.h"

namespace kt {

static float clamp(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }

void Toy::begin(Body *body, uint32_t seed) {
  body_ = body;
  rnd_ = seed ? seed : 1;
  for (int i = 0; i < n_; i++) {
    pos_[i] = goal_[i] = joints_[i].home;
    rate_[i] = joints_[i].speed;
  }
  idleIn_ = quietAfter;
  tell({WOKE, 0});
}

int Toy::chance(int n) {
  rnd_ ^= rnd_ << 13;
  rnd_ ^= rnd_ >> 17;
  rnd_ ^= rnd_ << 5;
  return n > 0 ? (int)(rnd_ % (uint32_t)n) : 0;
}

void Toy::tell(const Event &e) {
  if (tired_ && e.kind != SPOKE && e.kind != SLEPT) return;  // empty batteries: it stays asleep
  bool person = e.kind == HEARD || e.kind == TOUCHED || e.kind == LIFTED || e.kind == SEEN;
  if (person) since_ = 0;
  if (asleep_) {
    if (!person) return;  // noises alone don't wake it
    wake();
  }
  if (e.kind == LIFTED || e.kind == PUT_DOWN) hold(e.kind == LIFTED);
  if (e.kind == HEARD) body_->hush();  // stops talking to listen
  if (e.kind != SPOKE && e.kind != LET_GO) idleIn_ = quietAfter + chance(40) * 0.1f;
  on(e);
}

void Toy::play(const Act &act) {
  act_ = &act;
  actTime_ = 0;
  next_ = 0;
}

void Toy::playOne(const Act *const *acts, int n) { play(*acts[chance(n)]); }

void Toy::stopAct() { act_ = nullptr; }

void Toy::moveTo(int j, float angle, float ms) {
  if (j < 0 || j >= n_ || (held_ && !movesInHand(j))) return;
  const Joint &J = joints_[j];
  goal_[j] = clamp(angle, J.lo, J.hi);
  float need = ms > 0 ? fabsf(goal_[j] - pos_[j]) / (ms / 1000) : J.speed;
  rate_[j] = clamp(need, 2, J.speed);
}

void Toy::setNow(int j, float angle) {
  if (j < 0 || j >= n_ || (held_ && !movesInHand(j))) return;
  goal_[j] = clamp(angle, joints_[j].lo, joints_[j].hi);
  rate_[j] = joints_[j].speed;
}

void Toy::homeAll(float ms) {
  for (int i = 0; i < n_; i++) moveTo(i, joints_[i].home, ms);
}

void Toy::glow(int rgb, float ms) {
  glowRgb_ = rgb;
  glowLeft_ = glowLen_ = ms > 1 ? ms / 1000 : 0.001f;
}

void Toy::sleep() {
  if (asleep_) return;
  act_ = nullptr;
  on({SLEPT, 0});
  asleep_ = true;
}

void Toy::wake() {
  asleep_ = false;
  act_ = nullptr;
  since_ = 0;
  on({WOKE, 0});
}

// In somebody's hands every motor switches off at once, so that nothing moves against a face or into hair.
void Toy::hold(bool on) {
  bool was = held_;
  held_ = on;
  if (on) {
    act_ = nullptr;
    for (int j = 0; j < n_; j++) {
      if (movesInHand(j)) continue;
      if (isWheel(j)) pos_[j] = joints_[j].home;
      goal_[j] = pos_[j];
      body_->servo(joints_[j].channel, 0);
      live_[j] = false;
    }
  } else if (was) {
    homeAll(700);
  }
}

bool Toy::resting() const {
  for (int j = 0; j < n_; j++)
    if (live_[j]) return false;
  return true;
}

// The motion board may sit any way round: the toy learns which way is up while it stands still after switching on,
// and doesn't move before that. Later it counts as picked up when it tips too far, or when it is
// moved about while its own motors rest. It has to be still and upright for a second to count as put down.
void Toy::feel(float x, float y, float z) {
  const float in[3] = {x, y, z}, dt = 0.02f;
  float jerk = 0, long_ = 0, along = 0;
  for (int i = 0; i < 3; i++) {
    now_[i] += (in[i] - now_[i]) * 0.3f;
    slow_[i] += (in[i] - slow_[i]) * 0.04f;
    jerk += (now_[i] - slow_[i]) * (now_[i] - slow_[i]);
    long_ += now_[i] * now_[i];
    along += now_[i] * up_[i];
  }
  jerk = sqrtf(jerk);
  calm_ = jerk < 0.05f ? calm_ + dt : 0;
  if (!knows_) {
    if (!held_) tell({LIFTED, 0});
    if (calm_ < 2 || long_ < 0.6f || long_ > 1.5f) return;
    for (int i = 0; i < 3; i++) up_[i] = slow_[i] / sqrtf(long_);
    knows_ = true;
    tell({PUT_DOWN, 0});
    return;
  }
  float angle = acosf(clamp(along / (sqrtf(long_) + 1e-6f), -1, 1)) * 57.296f;
  tilt_ = angle > tipAngle() ? tilt_ + dt : 0;
  shake_ = resting() && jerk > 0.06f ? shake_ + dt : shake_ > 0 ? shake_ - dt * 0.5f : 0;
  if (!held_ && (tilt_ > 0.1f || shake_ > 0.4f)) tell({LIFTED, 0});
  else if (held_ && calm_ > 1 && angle < 12) { shake_ = 0; tell({PUT_DOWN, 0}); }
}

// Four AA cells. Below about 1.05 V each they are empty, and going on would harm them.
void Toy::battery(float volts) {
  if (volts < 1) return;  // not measured: running from USB
  if (volts < 4.2f) lowFor_ += 1; else lowFor_ = 0;
  if (lowFor_ >= 5 && !tired_) {
    sleep();
    tired_ = true;
  }
}

void Toy::send(int j) {
  const Joint &J = joints_[j];
  // A micro servo turns 180 degrees between about 500 and 2500 microseconds.
  float us = 1500 + J.sign * (pos_[j] + trim_[j] - J.mid) * (2000.0f / 180.0f);
  body_->servo(J.channel, clamp(us, 520, 2480));
  live_[j] = true;
}

void Toy::tick(float dt) {
  clock_ += dt;
  since_ += dt;

  if (act_) {
    actTime_ += dt * 1000;
    const Act *mine = act_;
    while (act_ == mine && next_ < mine->count && mine->steps[next_].at <= actTime_) {
      const Step &s = mine->steps[next_++];
      switch (s.kind) {
        case MOVE: moveTo(s.a, s.b, s.over); break;
        case SOUND: body_->sound(s.a); break;
        case CLIP: body_->clip(s.a); break;
        case LIGHT: glow(s.a, s.b); break;
        case DO: doIt(s.a); break;
      }
    }
    if (act_ == mine && next_ >= mine->count) act_ = nullptr;
  }

  if (!asleep_) every(dt);

  legs_ += dt;
  for (int j = 0; j < n_; j++)
    if (joints_[j].holds && fabsf(goal_[j] - pos_[j]) > 1e-3f) legs_ = 0;
  for (int j = 0; j < n_; j++) {
    float d = goal_[j] - pos_[j];
    float most = rate_[j] * dt;
    if (fabsf(d) > 1e-3f) {
      pos_[j] += clamp(d, -most, most);
      still_[j] = 0;
      send(j);
    } else {
      still_[j] += dt;
      bool keep = joints_[j].holds && !held_ && !asleep_ && legs_ < LEGS_OFF_AFTER;
      if (keep && !live_[j]) send(j);
      if (!keep && live_[j] && still_[j] > REST_AFTER) {
        body_->servo(joints_[j].channel, 0);
        live_[j] = false;
      }
    }
  }

  if (glowLeft_ > 0) {
    glowLeft_ -= dt;
    float x = clamp(glowLeft_ / glowLen_, 0, 1), k = sinf(x * 3.14159f);  // fades in and out, never flashes
    int c = (int)(k * 9);
    body_->light(((glowRgb_ >> 8) & 15) * c, ((glowRgb_ >> 4) & 15) * c, (glowRgb_ & 15) * c);
  }

  bool talking = body_->talking();
  if (wasTalking_ && !talking) tell({SPOKE, 0});
  wasTalking_ = talking;

  if (!asleep_) {
    if (since_ > sleepAfter) {
      sleep();
    } else if (!act_ && !talking) {
      idleIn_ -= dt;
      if (idleIn_ <= 0) {
        idleIn_ = quietAfter + chance(60) * 0.1f;
        idle();
      }
    }
  }
}

}  // namespace kt
