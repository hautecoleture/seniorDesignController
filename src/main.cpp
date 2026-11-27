#include <Arduino.h>
#include <Servo.h>

#include "Pins.h"
#include "Motor.h"
#include "FlipFilter.h"

// put function declarations here:


// test code
// cycle: forward, stop, reverse, stop ** led testing
const float kTargets[] = {1.0f, 0.0f, -1.0f, 0.0f};
const size_t kNumTargets = sizeof(kTargets) / sizeof(kTargets[0]);
size_t idx = 0;
uint32_t lastStep = 0, lastPrint = 0;

// motor object
Motor motor(pinMotorPWM, pinMotorA, pinMotorB, 20000);

// servo object
Servo servo;
FlipFilter filterServo(servo);

void setup() {
	Serial.begin(115200);

	// motor
	motor.begin();
  	motor.setRampRate(0.25f);
  	motor.setTarget(kTargets[idx]);
  	lastStep = millis();

	// servo
	pinMode(USER_BTN, INPUT);
	servo.attach(pinServo);
	filterServo.begin();
}

void loop() {
	filterServo.update();
	if (digitalRead(USER_BTN) == HIGH) {
		filterServo.start(); 
	}

	motor.update();
	const uint32_t now = millis();

	if (now - lastStep >= 6000) {
		lastStep = now;
		idx = (idx + 1) % kNumTargets;
		motor.setTarget(kTargets[idx]);
	}

	if (now - lastPrint >= 250) {
		lastPrint = now;
		Serial.println(motor.duty(), 3);
	}
}

// put function definitions here: