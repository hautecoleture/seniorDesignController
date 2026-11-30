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

// Grind cycles for a USER_BTN test run.
constexpr uint8_t kTestCycles = 3;

bool lastBtn = false;

uint32_t grindStartMs = 0;    // DEBUG: remove
bool wasGrinding = false;     // DEBUG: remove
uint32_t lastPrintMs = 0;     // DEBUG: remove

// DEBUG: remove. EC11 test state.
// kDebugEncoderRaw prints every raw A/B/SW change. Serial output can stall
// the loop when turning fast, so set it false to test the decoder alone.
constexpr bool kDebugEncoderRaw = true;
int32_t encoderPosition = 0;
uint8_t lastEncoderRaw = 0xFF;

void setup() {
  Serial.begin(115200);                       // DEBUG: remove
  Serial.println("Boot: B1 starts/stops a grind");  // DEBUG: remove

  // Will set globally
  analogWriteResolution(kPwmBits);
  analogWriteFrequency(kPwmHz);

  motor.begin();
  grinder.begin();
  filterServo.begin();
  filter.begin();
  rotaryButton.begin();

  // G4 pins reset to analog mode; B1 reads HIGH when pressed.
  pinMode(USER_BTN, INPUT);
}

void loop() {
  // Drivers
  motor.update();
  rotaryButton.update();

  // Behaviors
  grinder.update();
  filter.update();

  // B1 press edge toggles: start a grind, or stop one that's running. The
  // stop doubles as a quick kill switch while testing the real motor.
  const bool btn = (digitalRead(USER_BTN) == HIGH);
  if (btn && !lastBtn) {
    if (grinder.busy()) {
      grinder.stop();
      Serial.println("Grind stopped by B1");  // DEBUG: remove
    } else {
      grinder.start(kTestCycles);
    }
  }
  lastBtn = btn;

  // DEBUG: remove this block. Reports grind start/end and duty while running.
  const uint32_t now = millis();
  if (grinder.busy() && !wasGrinding) {
    grindStartMs = now;
    Serial.print("Grind start, cycles=");
    Serial.print(kTestCycles);
    Serial.print(", expect ~");
    // 1.5 s spin-up + 5.0 s per cycle + 0.5 s spin-down.
    Serial.print(2.0f + 5.0f * kTestCycles, 1);
    Serial.println(" s");
  }
  if (!grinder.busy() && wasGrinding) {
    Serial.print("Grind done after ");
    Serial.print((now - grindStartMs) / 1000.0f, 2);
    Serial.println(" s");
  }
  wasGrinding = grinder.busy();
  if (grinder.busy() && now - lastPrintMs >= 250) {
    lastPrintMs = now;
    Serial.print("  duty=");
    Serial.println(motor.duty(), 3);
  }

  // DEBUG: remove this block. EC11 test.
  // Raw pin levels: with the board's pull-ups, A and B should rest at 1 1
  // between detents and SW should read 1 until pressed (active-low).
  if (kDebugEncoderRaw) {
    const uint8_t raw = (digitalRead(kPinButtonA) == HIGH ? 0b100 : 0) |
                        (digitalRead(kPinButtonB) == HIGH ? 0b010 : 0) |
                        (digitalRead(kPinButtonSw) == HIGH ? 0b001 : 0);
    if (raw != lastEncoderRaw) {
      lastEncoderRaw = raw;
      Serial.print("  raw A=");
      Serial.print((raw >> 2) & 1);
      Serial.print(" B=");
      Serial.print((raw >> 1) & 1);
      Serial.print(" SW=");
      Serial.println(raw & 1);
    }
  }
  // Decoded output: one line per detent click and one per press.
  const int32_t delta = rotaryButton.readDelta();
  if (delta != 0) {
    encoderPosition += delta;
    Serial.print("Encoder delta=");
    Serial.print(delta);
    Serial.print(" position=");
    Serial.println(encoderPosition);
  }
  if (rotaryButton.wasPressed()) {
    Serial.print("Encoder pressed at position=");
    Serial.println(encoderPosition);
  }
}
