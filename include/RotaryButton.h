#ifndef ROTARYBUTTON_H
#define ROTARYBUTTON_H

#include <stdint.h>

class RotaryButton{
public:
    explicit RotaryButton(uint8_t pinA, uint8_t pinB, uint8_t pinSw);
    void begin();

private:
    uint8_t pinA_, pinB_, pinSw_;
};

#endif