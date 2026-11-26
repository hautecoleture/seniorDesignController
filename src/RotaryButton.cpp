#include <Arduino.h>
#include "RotaryButton.h"

RotaryButton::RotaryButton(uint8_t pinA, uint8_t pinB, uint8_t pinSw) 
    : pinA_(pinA), pinB_(pinB), pinSw_(pinSw) {}

void RotaryButton::begin() {
    pinMode(pinA_, INPUT);
    pinMode(pinB_, INPUT);
    pinMode(pinSw_, INPUT);
}