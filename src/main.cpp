#include <Arduino.h>

#include "Config.h"
#include "Pins.h"
#include "Grinder.h"
#include "FlipFilter.h"
#include "EC11.h"
#include "Display.h"

// Drivers
Motor motor(kPinMotorPwm, kPinMotorA, kPinMotorB, kPwmBits);
FilterServo filterServo(kPinServo);
EC11 rotaryButton(kPinButtonA, kPinButtonB, kPinButtonSw);
CharLcd lcd(kPinRs, kPinEn, kPinD4, kPinD5, kPinD6, kPinD7);

// Behaviors
Grinder grinder(motor);
FlipFilter filter(filterServo);
Display display(lcd);

// Grind cycles for a USER_BTN test run.
constexpr uint8_t kTestCycles = 3;

bool lastBtn = false;

void setup() {
  // Will set globally
  analogWriteResolution(kPwmBits);
  analogWriteFrequency(kPwmHz);

  motor.begin();
  grinder.begin();
  filterServo.begin();
  filter.begin();
  rotaryButton.begin();
  lcd.begin();
  display.begin();
  
  pinMode(USER_BTN, INPUT);
}

void loop() {
  // Drivers
  motor.update();
  rotaryButton.update();

  // Behaviors
  grinder.update();
  filter.update();
  display.update();

  // B1 press edge toggles: start a grind, or stop one that's running. The
  // stop doubles as a quick kill switch while testing the real motor.
  const bool btn = (digitalRead(USER_BTN) == HIGH);
  if (btn && !lastBtn) {
    if (grinder.busy()) {
      grinder.stop();
    } else {
      grinder.start(kTestCycles);
    }
  }
  lastBtn = btn;
}