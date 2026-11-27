/**
 * @file EC11.h
 * @brief EC11 rotary encoder with push switch, read by polling.
 *
 * Usage: begin() once in setup(), update() on every loop() pass. Then:
 *   readDelta()   detent clicks since the last call (+ = CW, - = CCW).
 *   wasPressed()  true once per press (debounced), then clears.
 *   isPressed()   debounced switch level, for hold behavior.
 *
 * Pins are plain inputs: the board supplies the pull-up resistors. The
 * switch is active-low (reads LOW when pressed).
 */
#ifndef EC11_H_
#define EC11_H_

#include <stdint.h>

class EC11 {
public:
  explicit EC11(uint32_t pinA, uint32_t pinB, uint32_t pinSw);
  EC11(const EC11&) = delete;
  EC11& operator=(const EC11&) = delete;

  void begin();
  void update();
  int32_t readDelta();
  bool wasPressed();
  bool isPressed() const { return swStable_; }

private:
  uint8_t readState() const;
  bool readSwitch() const;
  void updateRotation();
  void updateButton();

  uint32_t pinA_, pinB_, pinSw_;

  // Rotation
  uint8_t prevState_ = 0;
  int8_t subSteps_ = 0;
  int32_t clicks_ = 0;

  // Switch (true = pressed)
  bool swLastRaw_ = false;
  bool swStable_ = false;
  bool pressed_ = false;
  uint32_t swChangedAt_ = 0;
};

#endif  // EC11_H_
