/**
 * @file Config.h
 * @brief Settings for the coffee machine. Not wiring.
 */
#ifndef CONFIG_H_
#define CONFIG_H_

#include <stdint.h>
#include "CupSize.h"

// Global PWM
constexpr uint32_t kPwmBits = 12;
constexpr uint32_t kPwmHz   = 20000;

// Cup sizes. PLACEHOLDER grind cycles and brew times: tune on the machine.
constexpr CupSize kCups[] = {
  {"8oz",  2, 20000},
  {"12oz", 3, 30000},
  {"16oz", 4, 40000},
};
constexpr uint8_t kNumCups = sizeof(kCups) / sizeof(kCups[0]);
constexpr uint8_t kDefaultCup = 1;  // Highlighted when the menu opens.

// How long "Done!" stays up before going back to the ready screen.
constexpr uint32_t kDoneMs = 3000;

#endif  // CONFIG_H_
