/**
 * @file FilterServo.h
 * @brief A thin driver wrapper to avoid awkward syntax in main.cpp
 */
#ifndef FILTER_SERVO_H_
#define FILTER_SERVO_H_

#include <stdint.h>
#include <Servo.h>

class FilterServo {
public:
    explicit FilterServo(uint32_t pin) : pin_(pin) {}
    FilterServo(const FilterServo&) = delete;
    FilterServo& operator=(const FilterServo&) = delete;

    void begin()            { servo_.attach(pin_); }
    void write(uint8_t deg) { servo_.write(deg); }

private:
    Servo servo_;
    uint32_t pin_;
};

#endif  // FILTER_SERVO_H_