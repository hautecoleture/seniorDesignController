/*
clock speed == 170MHz, for duty cycle

*/
#include <Arduino.h>
#include "Motor.h"

namespace {
    constexpr uint32_t kPwmBits = 12;
    constexpr uint32_t kPwmMax  = (1u << kPwmBits) - 1;
}

Motor::Motor(uint16_t pwmPin, uint16_t dirAPin,  uint16_t dirBPin, uint32_t pwmHz) 
    : pwmPin_(pwmPin), dirAPin_(dirAPin), dirBPin_(dirBPin), pwmHz_(pwmHz) {}

void Motor::begin() {
    pinMode(dirAPin_, OUTPUT);
    pinMode(dirBPin_, OUTPUT);

    analogWriteResolution(kPwmBits);    // global ** this should be its own thing
    analogWriteFrequency(pwmHz_);       // global ** the same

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

    current_ = (fabsf(err) <= maxStep) ? target_ : current_ + copysignf(maxStep, err);
    apply();
}

void Motor::apply() {
    digitalWrite(dirAPin_, current_ > 0.0f ? HIGH : LOW);
    digitalWrite(dirBPin_, current_ < 0.0f ? HIGH : LOW);
    analogWrite(pwmPin_, static_cast<uint32_t>(fabsf(current_) * kPwmMax + 0.5f));
}
