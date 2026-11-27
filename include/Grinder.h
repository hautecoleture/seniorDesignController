/**
 * @file Grinder.h
 * @brief Non-blocking grind cycle: ramps the grinder motor through a timed
 *        sequence of duty setpoints, then stops.
 *
 * Usage: begin() once in setup() (after motor.begin()), update() on every
 * loop() pass, start() to run a cycle. stop() aborts immediately.
 */
#ifndef GRINDER_H_
#define GRINDER_H_

#include <stdint.h>
#include "Motor.h"

class Grinder {
public:
  explicit Grinder(Motor& motor);
  void begin();
  void start();
  void stop();
  void update();
  bool busy() const { return busy_; }

private:
  Motor& motor_;
  bool busy_ = false;
  uint8_t step_ = 0;
  uint32_t stepStart_ = 0;
};

#endif  // GRINDER_H_
