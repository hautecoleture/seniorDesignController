#ifndef FLIPFILTER_H
#define FLIPFILTER_H

#include <Servo.h>
#include <stdint.h>

class FlipFilter {
public:
    explicit FlipFilter(Servo& servo);
    void begin();
    void start();
    void update();
    bool busy() const { return busy_; };

private:
    Servo& servo_;
    bool busy_; 
    uint8_t step_;
    uint32_t stepStart_ = 0;
};

#endif