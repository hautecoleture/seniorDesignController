/**
 * @file CupSize.h
 * @brief One cup-size option: its menu label and how long to grind and brew.
 *
 * The table of sizes (kCups) lives in Config.h; main passes it to the
 * behaviors that need it.
 */
#ifndef CUP_SIZE_H_
#define CUP_SIZE_H_

#include <stdint.h>

struct CupSize {
  const char* label;    // menu text, e.g. "12oz"
  uint8_t grindCycles;  // burst cycles for Grinder::start()
  uint32_t brewMs;      // time spent in the brewing stage
};

#endif  // CUP_SIZE_H_
