/**
 * @file BrewCycle.h
 * @brief Runs one brew: grind, brew, then flip the filter to clean up.
 *
 * Usage: begin() once in setup(), update() on every loop() pass (after
 * grinder.update() and filter.update()). start(cup) runs the sequence;
 * stage() says which part is running, busy() is false once it's finished.
 * stop() halts the grinder right away and ends the cycle.
 *
 * Brewing has no hardware yet (no pump), so that stage is only a timer.
 */
#ifndef BREW_CYCLE_H_
#define BREW_CYCLE_H_

#include <stdint.h>
#include "CupSize.h"
#include "FlipFilter.h"
#include "Grinder.h"

class BrewCycle {
public:
  enum class Stage { kIdle, kGrinding, kBrewing, kCleaning };

  explicit BrewCycle(Grinder& grinder, FlipFilter& filter);
  void begin();
  void start(const CupSize& cup);
  void stop();
  void update();
  bool busy() const { return stage_ != Stage::kIdle; }
  Stage stage() const { return stage_; }

private:
  void enter(Stage stage, uint32_t now);

  Grinder& grinder_;
  FlipFilter& filter_;
  Stage stage_ = Stage::kIdle;
  uint32_t brewMs_ = 0;
  uint32_t stageStart_ = 0;
};

#endif  // BREW_CYCLE_H_
