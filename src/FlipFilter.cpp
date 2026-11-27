#include <Arduino.h>
#include "FlipFilter.h"

namespace {
    struct Step { uint8_t angle; uint16_t holdMs; };
}

constexpr Step flipSteps[] = {
    { 0,    750},
    {40,    300},   { 0,    300},
    {40,    300},   { 0,    300},
    {40,    300},   { 0,    800},
};
constexpr uint8_t numSteps = sizeof(flipSteps)/sizeof(flipSteps[0]);
constexpr uint8_t homeAngle = 180;

FlipFilter::FlipFilter(Servo& servo) : servo_(servo) {};

void FlipFilter::begin() {
    servo_.write(homeAngle);
}

void FlipFilter::start() {
    if (busy_) return;
    busy_ = true;
    step_ = 0;
    servo_.write(flipSteps[0].angle);
    stepStart_ = millis();
}

void FlipFilter::update() {
    if (!busy_) return;

    const uint32_t now = millis();
    if (now - stepStart_ < flipSteps[step_].holdMs) return;

    if (++step_ >= numSteps) {
        servo_.write(homeAngle);
        busy_ = false;
        return;
    }
    servo_.write(flipSteps[step_].angle);
    stepStart_ = now;
}