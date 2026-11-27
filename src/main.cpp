#include <Arduino.h>

#include "Motor.h"

// put function declarations here:

// test code
// cycle: forward, stop, reverse, stop ** led testing
const float kTargets[] = {1.0f, 0.0f, -1.0f, 0.0f};
const size_t kNumTargets = sizeof(kTargets) / sizeof(kTargets[0]);
size_t idx = 0;
uint32_t lastStep = 0, lastPrint = 0;

Motor motor(PB3, PB5, PA10, 20000);

void setup() {
	Serial.begin(115200);

	// motor
	motor.begin();
  	motor.setRampRate(0.25f);
  	motor.setTarget(kTargets[idx]);
  	lastStep = millis();
}

void loop() {
	// put your main code here, to run repeatedly:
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