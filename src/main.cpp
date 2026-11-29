#include <Arduino.h>

#include "Config.h"
#include "Pins.h"
#include "Grinder.h"
#include "FlipFilter.h"
#include "EC11.h"

// Drivers
Motor motor(kPinMotorPwm, kPinMotorA, kPinMotorB, kPwmBits);
FilterServo filterServo(kPinServo);
EC11 rotaryButton(kPinButtonA, kPinButtonB, kPinButtonSw);

// Behaviors
Grinder grinder(motor);
FlipFilter filter(filterServo);

void setup() {
  analogWriteResolution(kPwmBits);
  analogWriteFrequency(kPwmHz);

  motor.begin();
  grinder.begin();

  filterServo.begin();
  filter.begin();

  rotaryButton.begin();
}

void loop() {
  motor.update();
  grinder.update();
  filter.update();
  rotaryButton.update();

  if (digitalRead(USER_BTN) == HIGH) {
    filter.start(); 
  }
}
