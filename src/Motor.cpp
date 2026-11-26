#include <Arduino.h>
#include "Motor.h"

namespace {
    constexpr uint32_t kPwmBits = 12;
    constexpr uint32_t kPwmMax  = (1u << kPwmBits) - 1;
}

Motor::Motor(uint8_t pinPWM, uint8_t pinDirA,  uint8_t pinDirB, uint32_t pwmHz) 
    : pinPWM_(pinPWM), pinDirA_(pinDirA), pinDirB_(pinDirB), pwmHz_(pwmHz) {}

void Motor::begin() {
    pinMode(pinDirA_, OUTPUT);
    pinMode(pinDirB_, OUTPUT);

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
    digitalWrite(pinDirA_, current_ > 0.0f ? HIGH : LOW);
    digitalWrite(pinDirB_, current_ < 0.0f ? HIGH : LOW);
    analogWrite(pinPWM_, static_cast<uint32_t>(fabsf(current_) * kPwmMax + 0.5f));
}
