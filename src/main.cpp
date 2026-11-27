#include <Arduino.h>
#include <Servo.h>

#include "Config.h"
#include "Pins.h"
#include "Motor.h"
#include "FlipFilter.h"

// Drivers
Motor motor(kPinMotorPWM, kPinMotorA, kPinMotorB, kPwmBits);
FilterServo filterServo(kPinServo);

// Behaviors
FlipFilter filter(filterServo);

void setup() {
	analogWriteResolution(kPwmBits);
	analogWriteFrequency(kMotorPwmHz);
	
	motor.begin();
	filterServo.begin();
	filter.begin();
}

void loop() {
	motor.update();
	filter.update();

	if (digitalRead(USER_BTN) == HIGH) {
		filter.start(); 
	}
}
