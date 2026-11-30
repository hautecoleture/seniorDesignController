/**
 * @file Motor.cpp
 *
 * Direction encoding (VNH5019 INA/INB; verify against its datasheet):
 *   A=HIGH, B=LOW  -> forward
 *   A=LOW,  B=HIGH -> reverse
 *   A=LOW,  B=LOW  -> brake to GND (low-side switches on), not coast.
 * The VNH5019 also brakes during each PWM off-time.
 */
#include <Arduino.h>
#include "Motor.h"

Motor::Motor(
  uint32_t pwmPin, uint32_t dirAPin, uint32_t dirBPin, uint32_t pwmBits
) : pwmPin_(pwmPin), dirAPin_(dirAPin), dirBPin_(dirBPin),
  pwmMax_((1u << pwmBits) - 1) {}

void Motor::begin() {
  pinMode(dirAPin_, OUTPUT);
  pinMode(dirBPin_, OUTPUT);
  stop();
  lastUpdate_ = millis();
}

void Motor::setTarget(float duty) {
  target_ = constrain(duty, -1.0f, 1.0f);
}

void Motor::setRampRate(float perSec) {
  rampRate_ = perSec;
}

void Motor::stop() {
  target_ = current_ = 0.0f;
  apply();
}

void Motor::update() {
  const uint32_t now = millis();
  const float maxStep = rampRate_ * (now - lastUpdate_) * 1e-3f;
  lastUpdate_ = now;

  const float err = target_ - current_;
  if (err == 0.0f) return;

  if (fabsf(err) <= maxStep) {
    current_ = target_;
  } else {
    current_ += copysignf(maxStep, err);
  }
  apply();
}

void Motor::apply() {
  digitalWrite(dirAPin_, current_ > 0.0f ? HIGH : LOW);
  digitalWrite(dirBPin_, current_ < 0.0f ? HIGH : LOW);

  const uint32_t level = 
    static_cast<uint32_t>(fabsf(current_) * pwmMax_ + 0.5f);
  analogWrite(pwmPin_, level);
}
