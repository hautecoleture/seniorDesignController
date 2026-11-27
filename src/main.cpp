#include <Arduino.h>
#include <Servo.h>
#include "FlipFilter.h"

// put function declarations here:

Servo servo;
FlipFilter filterServo(servo);

void setup() {
	pinMode(USER_BTN, INPUT);
	servo.attach(PC11);
	filterServo.begin();
}

void loop() {
	filterServo.update();
	if (digitalRead(USER_BTN) == HIGH) {
		filterServo.start(); 
	}
}

// put function definitions here: