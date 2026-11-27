#ifndef MOTOR_H
#define MOTOR_H

#include <stdint.h>

class Motor{
public:
    /**
     * @brief Constructs a new Motor instance.
     * @param pwmPin Pin connected to PWM speed control input on the H Bridge.
     * @param dirAPin Pin connected to direction A on the H Bridge.
     * @param dirBPin Pin connected to direction B on the H Bridge.
     * @param pwmHz PWM frequency. Note that this applies to ALL analogWrite pins.
     **/

    explicit Motor(uint16_t pwmPin, uint16_t dirAPin, uint16_t dirBPin, uint32_t pwmHz);
    
    void begin();
    void update();
    void setTarget(float duty);
    void setRampRate(float perSec);
    void stop();
    float duty() const { return current_; }
private:
    void apply();

    uint16_t pwmPin_, dirAPin_, dirBPin_;
    uint32_t pwmHz_;

    float target_ = 0.0f;
    float current_ = 0.0f;
    float rampRate_ = 1.0f;
    uint32_t lastUpdate_ = 0;
};

#endif