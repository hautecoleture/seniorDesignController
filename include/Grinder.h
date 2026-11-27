#ifndef GRINDER_H_
#define GRINDER_H_

#include <stdint.h>
#include "Motor.h"

class Grinder {
public:
    explicit Grinder(Motor& motor);
    void begin();

private:
    Motor& motor_;
    bool busy_;
};

#endif  // GRINDER_H_