/**
 * @file EC11.cpp
 *
 * Rotation state = (A << 1) | B. One detent is a full cycle that rests at 11:
 *    CW: 11 10 00 01 11   (3 2 0 1 3)
 *   CCW: 11 01 00 10 11   (3 1 0 2 3)
 */
#include <Arduino.h>
#include "EC11.h"

namespace {
// Indexed by (prev << 2) | curr. A valid single-bit move gives +-1; no
// change, or a jump of both bits (missed step or noise), gives 0. Contact
// bounce flips one bit back and forth, so its +1/-1 pairs cancel.
constexpr int8_t kTransition[16] = {
  // curr: 00  01  10  11
           0, +1, -1,  0,   // prev 00
          -1,  0,  0, +1,   // prev 01
          +1,  0,  0, -1,   // prev 10
           0, -1, +1,  0,   // prev 11
};
constexpr uint8_t kRestState = 0b11;
constexpr int8_t kStepsPerDetent = 4;  // 2 on half-cycle EC11 variants.

// Typical EC11 switch bounce is a few ms; 20 ms leaves margin.
constexpr uint32_t kDebounceMs = 20;
}  // namespace

EC11::EC11(uint32_t pinA, uint32_t pinB, uint32_t pinSw)
    : pinA_(pinA), pinB_(pinB), pinSw_(pinSw) {}

void EC11::begin() {
  // INPUT, not INPUT_PULLUP: the perfboard already has 10k pull-ups.
  pinMode(pinA_, INPUT);
  pinMode(pinB_, INPUT);
  pinMode(pinSw_, INPUT);

  // Seed from the real pins so the first update() sees no fake rotation,
  // and a switch held at boot doesn't count as a press.
  prevState_ = readState();
  swLastRaw_ = swStable_ = readSwitch();
  swChangedAt_ = millis();
}

void EC11::update() {
  updateRotation();
  updateButton();
}

int32_t EC11::readDelta() {
  const int32_t delta = clicks_;
  clicks_ = 0;
  return delta;
}

bool EC11::wasPressed() {
  const bool pressed = pressed_;
  pressed_ = false;
  return pressed;
}

uint8_t EC11::readState() const {
  return (digitalRead(pinA_) == HIGH ? 0b10 : 0) |
         (digitalRead(pinB_) == HIGH ? 0b01 : 0);
}

bool EC11::readSwitch() const {
  return digitalRead(pinSw_) == LOW;  // Active-low.
}

void EC11::updateRotation() {
  const uint8_t state = readState();
  if (state == prevState_) return;

  subSteps_ += kTransition[(prevState_ << 2) | state];
  prevState_ = state;

  // Count only at the detent. Resetting there also drops partial cycles
  // (a nudge that springs back, or a missed step) so counts stay in sync.
  if (state == kRestState) {
    if (subSteps_ >= kStepsPerDetent) {
      ++clicks_;
    } else if (subSteps_ <= -kStepsPerDetent) {
      --clicks_;
    }
    subSteps_ = 0;
  }
}

void EC11::updateButton() {
  const uint32_t now = millis();
  const bool raw = readSwitch();

  // Any change restarts the timer; a level is accepted only once it has
  // held for kDebounceMs.
  if (raw != swLastRaw_) {
    swLastRaw_ = raw;
    swChangedAt_ = now;
  } else if (raw != swStable_ && now - swChangedAt_ >= kDebounceMs) {
    swStable_ = raw;
    if (swStable_) pressed_ = true;  // Press edge only, not release.
  }
}
