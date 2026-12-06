#include <Arduino.h>
#include "BrewCycle.h"

BrewCycle::BrewCycle(Grinder& grinder, FlipFilter& filter)
    : grinder_(grinder), filter_(filter) {}

void BrewCycle::begin() {
  stage_ = Stage::kIdle;
}

void BrewCycle::start(const CupSize& cup) {
  if (busy()) return;
  brewMs_ = cup.brewMs;
  grinder_.start(cup.grindCycles);
  enter(Stage::kGrinding, millis());
}

void BrewCycle::stop() {
  // Only the grinder is dangerous to leave running. If the filter is mid-
  // shake it finishes on its own and returns home.
  grinder_.stop();
  stage_ = Stage::kIdle;
}

void BrewCycle::update() {
  const uint32_t now = millis();

  // Each stage waits for its own end condition, then starts the next one.
  switch (stage_) {
    case Stage::kIdle:
      break;
    case Stage::kGrinding:
      if (!grinder_.busy()) enter(Stage::kBrewing, now);
      break;
    case Stage::kBrewing:
      if (now - stageStart_ >= brewMs_) {
        filter_.start();
        enter(Stage::kCleaning, now);
      }
      break;
    case Stage::kCleaning:
      if (!filter_.busy()) stage_ = Stage::kIdle;
      break;
  }
}

void BrewCycle::enter(Stage stage, uint32_t now) {
  stage_ = stage;
  stageStart_ = now;
}
