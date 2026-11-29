/**
 * @file  CharLcd.h
 * @brief Thin wrapper around LiquidCrystal for a 16x2 character LCD in 4-bit
 *        mode (RW tied to GND).
 *
 * Usage: begin() once in setup(), then clear(), setCursor(), and print().
 * print() takes anything LiquidCrystal can print (text, ints, floats).
 */
#ifndef CHAR_LCD_H_
#define CHAR_LCD_H_

#include <stdint.h>
#include <LiquidCrystal.h>

class CharLcd {
public:
  explicit CharLcd(uint32_t pinRs, uint32_t pinEn, uint32_t pinD4,
                   uint32_t pinD5, uint32_t pinD6, uint32_t pinD7)
      : lcd_(pinRs, pinEn, pinD4, pinD5, pinD6, pinD7) {}
  CharLcd(const CharLcd&) = delete;
  CharLcd& operator=(const CharLcd&) = delete;

  // LiquidCrystal's constructor already inits as 1 line, before setup().
  // Re-init here, once the board is up, with the real size.
  void begin() { lcd_.begin(kCols, kRows); }

  void clear() { lcd_.clear(); }
  void setCursor(uint8_t col, uint8_t row) { lcd_.setCursor(col, row); }

  template <typename T>
  void print(const T& value) { lcd_.print(value); }

private:
  static constexpr uint8_t kCols = 16;
  static constexpr uint8_t kRows = 2;

  LiquidCrystal lcd_;
};

#endif  // CHAR_LCD_H_
