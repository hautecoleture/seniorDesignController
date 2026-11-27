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
struct Step { float duty; uint16_t holdMs; float rampRate; };

constexpr float kDutyStart  = 0.1f;
constexpr float kDutyOff    = 0.0f;
constexpr float kDutyMax    = 0.5f;
constexpr Step kGrindSteps[] = {
  {kDutyStart, 1500,  1.0f},
  {  kDutyOff, 500 , 10.0f},
  { -kDutyMax, 500 , 10.0f},
  {  kDutyOff, 500 , 10.0f},
  {  kDutyMax, 3000, 10.0f},
  {  kDutyOff, 500 , 10.0f},
  { -kDutyMax, 500 , 10.0f},
  {  kDutyOff, 500 , 10.0f},
  {  kDutyMax, 3000, 10.0f},
  {  kDutyOff, 500 , 10.0f},
  { -kDutyMax, 500 , 10.0f},
  {  kDutyOff, 500 , 10.0f},
  {  kDutyMax, 3000, 10.0f},
  {  kDutyOff, 500 , 10.0f},
  { -kDutyMax, 500 , 10.0f},
  {  kDutyOff, 500 , 10.0f},
  {  kDutyMax, 3000, 10.0f},
  {  kDutyOff, 500 , 10.0f},
  { -kDutyMax, 500 , 10.0f},
  {  kDutyOff, 500 , 10.0f},
  {  kDutyMax, 3000, 10.0f},
  {  kDutyOff, 500 , 10.0f},
};

constexpr uint8_t kNumSteps = sizeof(kGrindSteps)/sizeof(kGrindSteps[0]);
}   // namespace

Grinder::Grinder(Motor& motor) : motor_(motor) {}

void Grinder::begin() {
  motor_.stop();
}

void Grinder::start() {
  if (busy_) return;
  busy_ = true;
  step_ = 0;
  motor_.setTarget(kGrindSteps[0].duty);
  motor_.setRampRate(kGrindSteps[0].rampRate);
  stepStart_ = millis();
}

void Grinder::stop() {
  motor_.stop();
  busy_ = false;
}

void Grinder::update() {
  if (!busy_) return;

  const uint32_t now = millis();
  if (now - stepStart_ < kGrindSteps[step_].holdMs) return;

  if (++step_ >= kNumSteps) {
    motor_.stop();
    busy_ = false;
    return;
  }
  motor_.setTarget(kGrindSteps[step_].duty);
  motor_.setRampRate(kGrindSteps[step_].rampRate);
  stepStart_ = now;
}
