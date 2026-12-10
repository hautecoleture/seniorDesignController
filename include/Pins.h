/**
 * @file Pins.h
 * @brief Pin assignments for the Nucleo-G474RE.
 *
 * ST morpho headers (verify against UM2505 CN7/CN10 tables).
 * (D0)/(D1) = second connection to the same pin.
 *
 *                 CN7
 *   ARD  NAME    PIN  PIN  NAME    ARD
 *        PC10      1  2    PC11
 *        PC12      3  4    PD2
 *        VDD       5  6    E5V
 *   D15  PB8       7  8    GND
 *        NC        9  10   NC
 *        NC       11  12   IOREF
 *        PA13     13  14   RESET
 *        PA14     15  16   3V3
 *        PA15     17  18   5V
 *        GND      19  20   GND
 *        PB7      21  22   GND
 *        PC13     23  24   VIN
 *        PC14     25  26   NC
 *        PC15     27  28   PA0     A0
 *        PF0      29  30   PA1     A1
 *        PF1      31  32   PA4     A2
 *        VBAT     33  34   PB0     A3
 *        PC2      35  36   PC1     A4
 *        PC3      37  38   PC0     A5
 *
 *                 CN10
 *   ARD  NAME    PIN  PIN  NAME    ARD
 *        PC9       1  2    PC8
 *   D15  PB8       3  4    PC6
 *   D14  PB9       5  6    PC5     (D0)
 *        VREFP     7  8    5V_CHGR
 *        GND       9  10   NC
 *   D13  PA5      11  12   PA12
 *   D12  PA6      13  14   PA11
 *   D11  PA7      15  16   PB12
 *   D10  PB6      17  18   PB11
 *   D9   PC7      19  20   GND
 *   D8   PA9      21  22   PB2
 *   D7   PA8      23  24   PB1
 *   D6   PB10     25  26   PB15
 *   D5   PB4      27  28   PB14
 *   D4   PB5      29  30   PB13
 *   D3   PB3      31  32   AGND
 *   D2   PA10     33  34   PC4     (D1)
 *   D1   PC4      35  36   NC
 *   D0   PC5      37  38   NC
 *
 * Special-purpose pins (avoid, or use with care):
 *   PA13, PA14  SWDIO / SWCLK: programming and debug. Never use.
 *   PB3         SWO trace. OK as GPIO/PWM; only loses SWV trace.
 *   PB4         NJTRST (JTAG reset). OK as GPIO when using SWD.
 *   PB8         Also BOOT0. Avoid driving it at reset.
 *   PA11, PA12  USB D-/D+, FDCAN1.
 *   PA5         On-board LD2; anything here also drives the LED.
 *   PC13        User button B1 (reads HIGH when pressed).
 *   PC14, PC15  32 kHz crystal.   PF0, PF1  24 MHz crystal.
 */
#ifndef PINS_H_
#define PINS_H_

#include <Arduino.h>

constexpr uint32_t kPinMotorA    = PB15; // CN10-26
constexpr uint32_t kPinMotorPwm  = PB14; // CN10-28
constexpr uint32_t kPinMotorB    = PB13; // CN10-30

constexpr uint32_t kPinServo     = PC11; //  CN7-2

constexpr uint32_t kPinEncoderA  = PA10; // CN10-33
constexpr uint32_t kPinEncoderSw = PC4;  // CN10-35
constexpr uint32_t kPinEncoderB  = PC5;  // CN10-37

constexpr uint32_t kPinLcdRs     = PC7;  // CN10-19
constexpr uint32_t kPinLcdEn     = PA9;  // CN10-21
constexpr uint32_t kPinLcdD4     = PA8;  // CN10-23
constexpr uint32_t kPinLcdD5     = PB10; // CN10-25
constexpr uint32_t kPinLcdD6     = PB4;  // CN10-27
constexpr uint32_t kPinLcdD7     = PB5;  // CN10-29

#endif  // PINS_H_
