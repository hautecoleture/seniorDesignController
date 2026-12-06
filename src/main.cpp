#include <Arduino.h>

#include "Config.h"
#include "Pins.h"
#include "BrewCycle.h"
#include "Display.h"
#include "EC11.h"
#include "FlipFilter.h"
#include "Grinder.h"

// Drivers
Motor motor(kPinMotorPwm, kPinMotorA, kPinMotorB, kPwmBits);
FilterServo filterServo(kPinServo);
EC11 encoder(kPinEncoderA, kPinEncoderB, kPinEncoderSw);
CharLcd lcd(kPinLcdRs, kPinLcdEn, kPinLcdD4, kPinLcdD5, kPinLcdD6,
    kPinLcdD7);

// Behaviors
Grinder grinder(motor);
FlipFilter filter(filterServo);
BrewCycle brew(grinder, filter);
Display display(lcd, kCups, kNumCups);

// App state: READY -> SELECTING -> RUNNING -> DONE -> (kDoneMs) -> READY.
enum class AppState { kReady, kSelecting, kRunning, kDone };

AppState appState = AppState::kReady;
uint8_t selectedCup = kDefaultCup;
uint32_t doneAt = 0;
bool lastUserBtn = false;

// Moves the selection by `turns` clicks, stopping at the ends of the list.
uint8_t moveSelection(uint8_t cup, int32_t turns) {
  const int32_t next = static_cast<int32_t>(cup) + turns;
  return static_cast<uint8_t>(constrain(next, 0, kNumCups - 1));
}

const char* stageText(BrewCycle::Stage stage) {
  switch (stage) {
    case BrewCycle::Stage::kGrinding: return "Grinding...";
    case BrewCycle::Stage::kBrewing:  return "Brewing...";
    case BrewCycle::Stage::kCleaning: return "Cleaning up...";
    default:                          return "";
  }
}

// Picks the screen for the current state. Called every pass; Display only
// redraws when the text actually changes.
void showState() {
  switch (appState) {
    case AppState::kReady:
      display.showReady();
      break;
    case AppState::kSelecting:
      display.showCupMenu(selectedCup);
      break;
    case AppState::kRunning:
      display.showStatus(stageText(brew.stage()));
      break;
    case AppState::kDone:
      display.showStatus("Done!");
      break;
  }
}

void setup() {
  // Global: affects every analogWrite pin, so set before any driver begin().
  analogWriteResolution(kPwmBits);
  analogWriteFrequency(kPwmHz);

  // Drivers
  motor.begin();
  filterServo.begin();
  encoder.begin();
  lcd.begin();

  // Behaviors
  grinder.begin();
  filter.begin();
  brew.begin();
  display.begin();

  // G4 pins reset to analog mode, so digitalRead needs pinMode first.
  pinMode(USER_BTN, INPUT);
}

void loop() {
  // Drivers
  motor.update();
  encoder.update();

  // Behaviors
  grinder.update();
  filter.update();
  brew.update();
  display.update();

  // Read encoder events every pass, in every state, so a click made during
  // a brew doesn't fire later in the menu.
  const int32_t turns = encoder.readDelta();
  const bool pressed = encoder.wasPressed();
  const uint32_t now = millis();

  switch (appState) {
    case AppState::kReady:
      // This rotation only wakes the menu; it doesn't move the selection.
      if (turns != 0) {
        selectedCup = kDefaultCup;
        appState = AppState::kSelecting;
      }
      break;
    case AppState::kSelecting:
      selectedCup = moveSelection(selectedCup, turns);
      if (pressed) {
        brew.start(kCups[selectedCup]);
        appState = AppState::kRunning;
      }
      break;
    case AppState::kRunning:
      if (!brew.busy()) {
        doneAt = now;
        appState = AppState::kDone;
      }
      break;
    case AppState::kDone:
      if (now - doneAt >= kDoneMs) appState = AppState::kReady;
      break;
  }

  // B1 is an emergency stop: halt the grinder and go back to READY.
  const bool userBtn = (digitalRead(USER_BTN) == HIGH);
  if (userBtn && !lastUserBtn) {
    brew.stop();
    appState = AppState::kReady;
  }
  lastUserBtn = userBtn;

  showState();
}
