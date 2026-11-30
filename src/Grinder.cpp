#include <Arduino.h>
#include "Grinder.h"

namespace {
/**
 * Each step sets a motor target and ramp rate; Motor::update() ramps toward
 * the target. holdMs is measured from when the step is commanded, so it
 * includes ramp time.
 * 
 * Reduced duty for testing; the old UNO sketch ran at 1.0.
 */
// duty: -1 to 1. holdMs: ms. rampRate: duty change per second (1.0 = 0 to
// full in 1 s). A step's ramp must finish within its hold, or the next step
// starts before the motor reaches the target.
struct Step { float duty; uint16_t holdMs; float rampRate; };
constexpr float kDutyOff    = 0.0f;
constexpr float kDutyMax    = 0.7f;
// Soft start: 0 to kDutyMax in 1 s, then 0.5 s at speed.
constexpr float kUpRamp     = 0.5f;
// Fast enough that every cycle step reaches its target (0.5 in 50 ms).
constexpr float kCycleRamp  = 10.0f;
constexpr float kDownRamp   = 10.0f;
// THESE MAY NEED TO BE TUNED!!
constexpr Step kSpinUp = {kDutyMax, 1500,  kUpRamp};
constexpr Step kCycle[] = { 
  {  kDutyOff, 500 , kCycleRamp},
  { -kDutyMax, 1000, kCycleRamp},
  {  kDutyOff, 500 , kCycleRamp},
  {  kDutyMax, 3000, kCycleRamp},
};
constexpr Step kSpinDown = {  kDutyOff, 500 , kDownRamp};
constexpr uint8_t kCycleLen = sizeof(kCycle)/sizeof(kCycle[0]);

// Maps a flat step index to spin-up, a repeating cycle step, or spin-down.
const Step& stepAt(uint16_t i, uint16_t numSteps) {
  if (i == 0)  return kSpinUp;
  if (i == numSteps - 1) return kSpinDown;
  return kCycle[(i - 1) % kCycleLen];
}
}   // namespace

Grinder::Grinder(Motor& motor) : motor_(motor) {}

void Grinder::begin() {
  motor_.stop();
}

void Grinder::start(uint8_t cycles) {
  if (busy_) return;
  busy_ = true;
  step_ = 0;
  numSteps_ = 2 + kCycleLen * cycles;
  motor_.setTarget(kSpinUp.duty);
  motor_.setRampRate(kSpinUp.rampRate);
  stepStart_ = millis();
}

void Grinder::stop() {
  motor_.stop();
  busy_ = false;
}

void Grinder::update() {
  if (!busy_) return;

  const uint32_t now = millis();
  const Step& current = stepAt(step_, numSteps_);
  if (now - stepStart_ < current.holdMs) return;

  if (++step_ >= numSteps_) {
    motor_.stop();
    busy_ = false;
    return;
  }
  const Step& next = stepAt(step_, numSteps_);
  motor_.setTarget(next.duty);
  motor_.setRampRate(next.rampRate);
  stepStart_ = now;

  Serial.print("Grinder step ");  // DEBUG: remove
  Serial.print(step_);            // DEBUG: remove
  Serial.print("/");              // DEBUG: remove
  Serial.print(numSteps_ - 1);    // DEBUG: remove
  Serial.print(" target=");       // DEBUG: remove
  Serial.println(next.duty, 2);   // DEBUG: remove
}