#include <Arduino.h>
#include "FlipFilter.h"

namespace {
struct Step { uint8_t angle; uint16_t holdMs; };

constexpr Step kFlipSteps[] = {
    { 0,    750},
    {40,    300},   { 0,    300},
    {40,    300},   { 0,    300},
    {40,    300},   { 0,    800},
};
constexpr uint8_t kNumSteps = sizeof(kFlipSteps)/sizeof(kFlipSteps[0]);
constexpr uint8_t kHomeAngle = 180;
}   // namespace

FlipFilter::FlipFilter(FilterServo& servo) : filterServo_(servo) {}

void FlipFilter::begin() {
    filterServo_.write(kHomeAngle);
}

void FlipFilter::start() {
    if (busy_) return;
    busy_ = true;
    step_ = 0;
    filterServo_.write(kFlipSteps[0].angle);
    stepStart_ = millis();
}

void FlipFilter::update() {
    if (!busy_) return;

    const uint32_t now = millis();
    if (now - stepStart_ < kFlipSteps[step_].holdMs) return;

    if (++step_ >= kNumSteps) {
        filterServo_.write(kHomeAngle);
        busy_ = false;
        return;
    }
    filterServo_.write(kFlipSteps[step_].angle);
    stepStart_ = now;
}