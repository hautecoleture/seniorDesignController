# Coffee Machine Design Project

![GitHub Release](https://img.shields.io/github/v/release/hautecoleture/seniorDesignController?display_name=release)
[![build](https://github.com/hautecoleture/seniorDesignController/actions/workflows/platformio.yml/badge.svg?branch=main)](https://github.com/hautecoleture/seniorDesignController/actions/workflows/platformio.yml)
![GitHub License](https://img.shields.io/github/license/hautecoleture/seniorDesignController)

![An image of the coffee machine assembly](./img/finalAssemPhoto.PNG)

Firmware for the one-touch coffee grinder subassembly built for ME 574
(Applied Engineering Design) at Kansas State University. It runs on an
STM32 NUCLEO-G474RE and is a modular, non-blocking rewrite of the
single-file Arduino UNO sketch used during prototyping.

## What it does

- **Grinder:** drives a 12 V gearmotor through an H-bridge with ramped
  speed changes and a timed grind cycle that alternates direction to
  clear jams.
- **Filter flip:** a servo flips and shakes the filter to dump grounds.
- **User input:** an EC11 rotary encoder with push switch for menu
  navigation and selection.
- **Display:** a 16x2 character LCD.

## Hardware

| Part | Role |
|---|---|
| ST [NUCLEO-G474RE](https://www.st.com/en/evaluation-tools/nucleo-g474re.html) | Main controller (STM32G474RE, Cortex-M4F) |
| Shenzhen Sunshine Technological Co. 12 V 5 A power supply ([UL listing](https://productiq.ulprospector.com/en/profile/2664147/qqjq.e480515?term=sunshine%20technological%20co&page=1)) | Main power |
| Pololu [VNH5019 Motor Driver Carrier](https://www.pololu.com/product/1451) | H-bridge for the grinder motor |
| Pololu [D24V7F5 5 V Step-Down Regulator](https://www.pololu.com/product/5593) | 5 V rail for the controller |
| Pololu [12 V 70:1 Metal Gearmotor](https://www.pololu.com/product/4744) | Grinder drive |
| Tower Pro [MG90S Servo](https://towerpro.com.tw/product/mg90s-3/) | Filter flip |
| EC11 rotary encoder (manufacturer unknown; closest match: [Bourns PEC11L](https://www.bourns.com/docs/Product-Datasheets/PEC11L.pdf)) | User input |
| TINSHARP [TC1602A-01T 16x2 LCD](https://cdn-shop.adafruit.com/datasheets/TC1602A-01T.pdf) | Display |

## Building and uploading

Built with [PlatformIO](https://platformio.org/) using the STM32duino
Arduino core.

```bash
pio run                  # build
pio run -t upload        # flash over the on-board ST-LINK
pio device monitor       # serial monitor at 115200 baud
```

## Code layout

The code is split into three layers:

1. **Drivers** (`lib/`): one class per hardware type (`Motor`,
   `FilterServo`, `EC11`). Generic; pins are passed in.
2. **Behaviors** (`include/`, `src/`): one class per job (`Grinder`,
   `FlipFilter`). They command drivers and never touch pins directly.
3. **App** (`src/main.cpp`): wires everything together. The only file
   that includes `Pins.h` and `Config.h`.

Every module follows the same pattern: `begin()` once in `setup()`,
`update()` on every pass of `loop()`, and `start()`/`stop()` for
actuators. Nothing blocks or calls `delay()`.

Code follows the
[Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html).

## Status

- [x] Motor driver and grind cycle
- [x] Filter flip
- [x] Encoder rotation and push switch
- [x] LCD
- [x] Full one-touch sequence (grind, brew wait, flip)
- [ ] CAD files (*tenatively thinking these fit well here*)

## AI disclosure

The code contained in this project was developed with assistance from 
Anthropic's Claude. Claude explained concepts, reviewed my code for bugs and 
style, and checked builds.

## Project assignment

The original assignment, for context:

> You are an employee of Capstone Design Company. You and your fellow
> engineers are tasked with the design and development of new products for
> the company.
>
> Capstone Design does light manufacturing, primarily taking on the design,
> development, assembly, packaging, sales, and distribution of their
> products. All manufacturing is done by outside vendors; only assembly is
> done in-house.
>
> Your team has been tasked with designing a coffee machine that will
> provide one touch fresh ground coffee appropriate for typical kitchen use.
> The heating and dispensing of the water are a known aspect of a coffee
> machines; therefore, you will not need to be concerned with that aspect.
>
> The following is an initial list of requirements for the device:
> - The device must be easy to use and maintain.
> - The device should be appropriate for typical kitchen use.
> - The device should work “one touch”, only requiring restocking and
>   disposal periodically.
> - Your team will design, fabricate, and demonstrate the subassembly that
>   deals with handles the storage of beans, measuring, grinding and
>   disposal of the beans, this also will include the management of a
>   filtering system.
> - Your team will also be expected to demonstrate how your subassembly
>   will integrate into a final design.
> - Don’t take an existing system on the market, modify, and rebrand. If
>   you do this, our company will be at the mercy of the original equipment
>   manufacturer.
> - Any part and process used in our product should not be a single source
>   item. We should not be at the mercy of a single source but have the
>   flexibility to source from several vendors and negotiate favorable
>   pricing.
> - Should be manufactured and sold for a profit (target selling price =
>   $150. Using a rule of thumb, this means the total cost of parts, in
>   volume quantity, should be no more than $37.50).
