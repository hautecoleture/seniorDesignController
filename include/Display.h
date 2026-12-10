/**
 * @file Display.h
 * @brief Draws the coffee machine's screens on the 16x2 CharLcd.
 *
 * Usage: begin() once in setup() (after lcd.begin()), update() on every
 * loop() pass. Call a show...() method to change the screen; it only
 * records the new text, and the next update() draws it. Calling a show...()
 * method every loop is fine: the LCD is only written when the text changes.
 */
#ifndef DISPLAY_H_
#define DISPLAY_H_

#include <stdint.h>
#include "CharLcd.h"
#include "CupSize.h"

class Display {
public:
  // `cups` is the cup-size table (kCups); it must outlive the Display.
  explicit Display(CharLcd& lcd, const CupSize* cups, uint8_t numCups);
  void begin();
  void update();

  // "Ready. Turn the" / "dial to begin."
  void showReady();
  // "Select Cup Size:" / "8oz [12oz] 16oz", brackets on cups[selected].
  void showCupMenu(uint8_t selected);
  // `status` on line 1 (cut to 16 characters), line 2 blank.
  void showStatus(const char* status);

private:
  static constexpr uint8_t kCols = 16;

  void setLines(const char* top, const char* bottom);
  static void padInto(char* line, const char* text);

  CharLcd& lcd_;
  const CupSize* cups_;
  uint8_t numCups_;
  char line1_[kCols + 1] = {};  // +1 for the '\0' that ends a C string.
  char line2_[kCols + 1] = {};
  bool dirty_ = false;          // text changed since update() last drew it.
};

#endif  // DISPLAY_H_
