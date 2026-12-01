#include <Arduino.h>
#include "Grinder.h"

namespace {

struct Step { float duty; uint16_t holdMs; float rampRate; };

constexpr float kDutyOff    = 0.0f;
constexpr float kDutyMax    = 0.7f;
constexpr float kUpRamp     = kDutyMax / 1.0f;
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
}