/**
 * @file Config.h
 * @brief Settings for the coffee machine. Not wiring.
 */
#ifndef CONFIG_H_
#define CONFIG_H_

#include <stdint.h>

// Global PWM
constexpr uint32_t kPwmBits     = 12;
constexpr uint32_t kMotorPwmHz  = 20000;

#endif  // CONFIG_H_