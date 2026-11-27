/**
 * @file Motor.h
 * @brief Brushed DC motor (including a gearbox)on an H-bridge (PWM enable + two
 *        direction pins), with non-blocking ramping.
 *
 * Duty is signed: -1.0 = full reverse, 0 = stopped, +1.0 = full forward.
 * Usage: begin() once in setup(), update() on every loop() pass.
 *
 * PWM resolution and frequency are global (they affect every analogWrite
 * pin), so set them once in setup() BEFORE begin():
 *     analogWriteResolution(kPwmBits);
 *     analogWriteFrequency(kMotorPwmHz);
 * and pass the same kPwmBits to the constructor.
 */
#ifndef MOTOR_H_
#define MOTOR_H_

#include <stdint.h>

class Motor{
public:
    /**
     * @param pwmPin    Timer-capable pin to the H-bridge PWM/enable input.
     * @param dirAPin   Pin to H-bridge direction input A.
     * @param dirBPin   Pin to H-bridge direction input B.
     * @param pwmBits   analogWrite resolution in use; must match the global
     *                  analogWriteResolution() setting.
     **/

    explicit Motor(uint32_t pwmPin, uint32_t dirAPin, uint32_t dirBPin, uint32_t pwmHz);
    Motor(const Motor&) = delete;
    Motor& operator = (const Motor&) = delete;
    
    void begin();
    void update();
    void setTarget(float duty);
    void setRampRate(float perSec);
    void stop();
    float duty() const { return current_; }
private:
    void apply();

    uint32_t pwmPin_, dirAPin_, dirBPin_;
    uint32_t pwmMax_;

    float target_ = 0.0f;
    float current_ = 0.0f;
    float rampRate_ = 1.0f;
    uint32_t lastUpdate_ = 0;
};

#endif  // MOTOR_H_