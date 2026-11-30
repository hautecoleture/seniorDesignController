#include <Arduino.h>
#include <string.h>
#include "Display.h"

namespace {
// Placeholder labels; these move to CupSize / Config.h with BrewCycle.
constexpr const char* kCupLabels[] = {"8oz", "12oz", "16oz"};
constexpr uint8_t kNumCups = sizeof(kCupLabels) / sizeof(kCupLabels[0]);
}  // namespace

Display::Display(CharLcd& lcd) : lcd_(lcd) {}

void Display::begin() {
  showReady();
}

void Display::update() {
  // LiquidCrystal blocks for ~100 us per character, so only redraw on change.
  if (!dirty_) return;
  lcd_.setCursor(0, 0);
  lcd_.print(line1_);
  lcd_.setCursor(0, 1);
  lcd_.print(line2_);
  dirty_ = false;
}

void Display::showReady() {
  setLines("Ready. Turn the", "dial to begin.");
}

void Display::showCupMenu(uint8_t selected) {
  // Builds e.g. "8oz [12oz] 16oz". strncat is limited to the space left, so
  // longer labels get cut off at 16 columns instead of overrunning the
  // buffer. An out-of-range `selected` just shows no brackets.
  char menu[kCols + 1] = {};
  for (uint8_t i = 0; i < kNumCups; ++i) {
    if (i > 0) strncat(menu, " ", kCols - strlen(menu));
    if (i == selected) strncat(menu, "[", kCols - strlen(menu));
    strncat(menu, kCupLabels[i], kCols - strlen(menu));
    if (i == selected) strncat(menu, "]", kCols - strlen(menu));
  }
  setLines("Select Cup Size:", menu);
}

void Display::showStatus(const char* status) {
  setLines(status, "");
}

void Display::setLines(const char* top, const char* bottom) {
  char newLine1[kCols + 1];
  char newLine2[kCols + 1];
  padInto(newLine1, top);
  padInto(newLine2, bottom);

  // Skip the redraw if nothing changed, so callers can show...() every loop.
  if (strcmp(newLine1, line1_) == 0 && strcmp(newLine2, line2_) == 0) return;

  memcpy(line1_, newLine1, sizeof(line1_));
  memcpy(line2_, newLine2, sizeof(line2_));
  dirty_ = true;
}

void Display::padInto(char* line, const char* text) {
  // Pad to the full width so a redraw overwrites all of the old text; that
  // avoids clear(), which blocks for 2 ms and flickers. Stop reading text at
  // its '\0': anything past it isn't part of the string.
  bool ended = false;
  for (uint8_t i = 0; i < kCols; ++i) {
    if (text[i] == '\0') ended = true;
    line[i] = ended ? ' ' : text[i];
  }
  line[kCols] = '\0';
}
