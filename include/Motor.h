#ifndef MOTOR_H
#define MOTOR_H

#include <stdint.h>

class Motor{
public:
    /**
     * @brief           Constructs a new Motor instance.
     * @param pinPWM    Pin connected to PWM speed control input on the H Bridge.
     * @param pinDirA   Pin connected to direction A on the H Bridge.
     * @param pinDirB   Pin connected to direction B on the H Bridge.
     * @param pwmHz     PWM frequency. Note that this applies to ALL analogWrite pins.
     **/

    explicit Motor(uint8_t pinPWM, uint8_t pinDirA, uint8_t pinDirB, uint32_t pwmHz);
    
    void begin();
    void update();
    void setTarget(float duty);
    void setRampRate(float perSec);
    void stop();
    float duty() const { return current_; }
private:
    void apply();

    uint8_t pinPWM_, pinDirA_, pinDirB_;
    uint32_t pwmHz_;

    float target_ = 0.0f;
    float current_ = 0.0f;
    float rampRate_ = 1.0f;
    uint32_t lastUpdate_ = 0;
};

#endif