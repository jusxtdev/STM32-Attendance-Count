# Smart Classroom Student Counter

An STM32-based, bidirectional student counter for a classroom entrance.
Two IR obstacle sensors detect entry and exit events, while a 16x2 LCD
displays the current occupancy count over I2C.

## Overview

The system uses one IR sensor for entry and another for exit. The STM32
reads both digital inputs and detects a HIGH-to-LOW transition when an
IR beam is broken.

- Entry event: increment the student count.
- Exit event: decrement the student count, provided it is greater than zero.
- Repeated triggers from the same sensor within 500 ms are ignored.
- The current count is displayed on a 16x2 I2C LCD.

The count is stored in RAM and therefore resets to zero after a power
cycle or reset.

## Features

- Bidirectional entry and exit counting
- Two independent IR obstacle sensors
- HIGH-to-LOW edge detection
- Per-sensor 500 ms debounce interval
- 16x2 LCD output over I2C
- 20 ms polling interval
- Prevents the count from becoming negative

## Hardware

| Component | Quantity | Purpose |
| --- | ---: | --- |
| STM32F103C8T6 development board (Blue Pill) | 1 | Main controller |
| IR obstacle sensor module (LM393) | 2 | Entry and exit detection |
| 16x2 LCD with I2C backpack (PCF8574) | 1 | Displays the count |
| Breadboard and jumper wires | 1 set | Circuit connections |
| USB cable | 1 | Power and programming |
| ST-Link V2 programmer | 1 | Programming and debugging |
| Passive buzzer module | 1 | Optional alert output (not used by the current firmware) |

## Software and Libraries

- Arduino IDE
- STM32 MCU based boards package (STM32duino)
- `Wire.h` (included with the board core)
- `LiquidCrystal_I2C` library

## Pin Connections

| Module | Module pin | STM32 Blue Pill connection |
| --- | --- | --- |
| Entry IR sensor | OUT | PA0 |
| Exit IR sensor | OUT | PA1 |
| Both IR sensors | VCC | 3.3 V |
| Both IR sensors | GND | GND |
| I2C LCD | SDA | PB7 (I2C1 SDA) |
| I2C LCD | SCL | PB6 (I2C1 SCL) |
| I2C LCD | VCC | 5 V |
| I2C LCD | GND | GND |

The LCD is configured with I2C address `0x27` in the firmware.

## How It Works

1. The STM32 configures PA0 and PA1 as digital inputs.
2. The LCD is initialized over I2C and displays the startup message and initial count.
3. The main loop reads both sensor inputs every 20 ms.
4. A sensor event is recognized when its input changes from HIGH to LOW.
5. Each sensor has its own timestamp. A new event is accepted only when more than 500 ms have elapsed since the previous accepted event from that sensor.
6. An entry event increments the count.
7. An exit event decrements the count only if the count is above zero.
8. The LCD is refreshed after an accepted count event.

### Event Logic

| Event | Detection | Action |
| --- | --- | --- |
| Student enters | PA0 changes HIGH -> LOW and the debounce interval has elapsed | Increment count |
| Student leaves | PA1 changes HIGH -> LOW and the debounce interval has elapsed | Decrement count if above zero |
| Beam remains blocked | No new HIGH-to-LOW transition | No change |
| Same sensor triggers within 500 ms | Debounce interval has not elapsed | Ignore event |

## Firmware

The firmware is provided as an Arduino sketch: `student-count-stm32.ino`.

Key configuration values:

```cpp
#define ENTRY_SENSOR PA0
#define EXIT_SENSOR  PA1

LiquidCrystal_I2C lcd(0x27, 16, 2);

int studentCount = 0;

bool entryPrevious = HIGH;
bool exitPrevious = HIGH;

unsigned long lastEntryTime = 0;
unsigned long lastExitTime = 0;

const unsigned long debounceTime = 500;
```

The main loop polls the sensors, detects falling edges, applies independent debounce timers, updates the count, and refreshes the LCD.

## Build and Upload

1. Install the Arduino IDE.
2. Install the STM32 MCU based boards package by STMicroelectronics (STM32duino).
3. Install the `LiquidCrystal_I2C` library.
4. Open `student-count-stm32.ino` in the Arduino IDE.
5. Select the appropriate STM32F1 / Blue Pill board configuration for the STM32F103C8T6.
6. Connect the hardware according to the pin table.
7. Upload the sketch using the configured programmer/upload method (for example, ST-Link).

## Limitations

- The entry and exit sensors must be positioned so that each detects traffic in its intended direction.
- If one person crosses both beams, the count can increase and then decrease.
- Two people passing the same sensor within 500 ms may be counted as one event.
- Bright sunlight or dark clothing can affect IR detection.
- The count is held in RAM and is lost on power-off or reset.
- The system uses independent entry and exit sensors; it does not determine direction from the order of two sensor triggers.
- The firmware polls the sensors rather than using external interrupts.

## Applications

- Classroom and seminar-hall occupancy display
- Library, laboratory, office, and shop entrance counting
- Occupancy-based automation of lights and fans