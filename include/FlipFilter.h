/**
 * @file FlipFilter.h
 * @brief Non-blocking filter flip: shakes the filter out with the servo, then
 *        returns it home (180 degrees).
 *
 * Usage: begin() once in setup() (after filterServo.begin()), update() on
 * every loop() pass, start() to run one flip. busy() is true until done.
 */
#ifndef FLIP_FILTER_H_
#define FLIP_FILTER_H_

#include <stdint.h>
#include "FilterServo.h"

class FlipFilter {
public:
  explicit FlipFilter(FilterServo& filterServo);
  void begin();
  void start();
  void update();
  bool busy() const { return busy_; }

private:
  FilterServo& filterServo_;
  bool busy_ = false;
  uint8_t step_ = 0;
  uint32_t stepStart_ = 0;
};

#endif  // FLIP_FILTER_H_
