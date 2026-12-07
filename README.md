# Smart Classroom Student Counter

An STM32-based, bidirectional student counter for a classroom entrance.
Two IR obstacle sensors detect entry and exit events, while a 16×2 LCD
displays the current occupancy count over I2C.

## Overview

The system uses one IR sensor for entry and another for exit. The STM32
reads both digital inputs and detects a HIGH-to-LOW transition when an
IR beam is broken.

-   Entry event: increment the student count.
-   Exit event: decrement the student count, provided it is greater than
    zero.
-   Repeated triggers from the same sensor within 500 ms are ignored.
-   The current count is displayed on a 16×2 I2C LCD.

The count is stored in RAM and therefore resets to zero after power-off
or reset.

## Features

-   Bidirectional entry and exit counting
-   Two independent IR obstacle sensors
-   HIGH-to-LOW edge detection
-   Per-sensor 500 ms debounce interval
-   16×2 LCD output over I2C
-   20 ms polling interval
-   Prevents the count from becoming negative

## Hardware

  ------------------------------------------------------------------------
  Component                                 Quantity Purpose
  --------------------- ---------------------------- ---------------------
  STM32F103C8T6                                    1 Main controller
  development board                                  
  (Blue Pill)                                        

  IR obstacle sensor                               2 Entry and exit
  module (LM393)                                     detection

  16×2 LCD with I2C                                1 Displays the count
  backpack (PCF8574)                                 

  Breadboard and jumper                        1 set Circuit connections
  wires                                              

  USB cable                                        1 Power and programming

  ST-Link V2 programmer                            1 Programming and
                                                     debugging

  Passive buzzer module                            1 Optional alert
                                                     output; not used by
                                                     the described
                                                     firmware
  ------------------------------------------------------------------------

## Software and Libraries

-   Arduino IDE
-   STM32 board package (STM32duino)
-   `Wire.h` (included with the board core)
-   `LiquidCrystal_I2C` library

## Pin Connections

  Module            Module pin   STM32 Blue Pill connection
  ----------------- ------------ ----------------------------
  Entry IR sensor   OUT          PA0
  Exit IR sensor    OUT          PA1
  Both IR sensors   VCC          3.3 V
  Both IR sensors   GND          GND
  I2C LCD           SDA          PB7 (I2C1 SDA)
  I2C LCD           SCL          PB6 (I2C1 SCL)
  I2C LCD           VCC          5 V
  I2C LCD           GND          GND

The LCD is configured with I2C address `0x27` in the firmware.

> **Hardware note:** The report specifies 3.3 V logic for the IR sensor
> outputs and a 5 V supply for the LCD backpack. Check the electrical
> requirements of the exact modules being used, especially the LCD
> backpack's I2C pull-up voltage, before connecting them to the STM32.

## How It Works

1.  The STM32 configures PA0 and PA1 as digital inputs.
2.  The LCD is initialized over I2C and displays the startup message and
    initial count.
3.  The main loop reads both sensor inputs every 20 ms.
4.  A sensor event is recognized when its input changes from HIGH to
    LOW.
5.  Each sensor has its own timestamp. A new event is accepted only when
    more than 500 ms have elapsed since the previous accepted event from
    that sensor.
6.  An entry event increments the count.
7.  An exit event decrements the count only if the count is above zero.
8.  The LCD is refreshed after an accepted count event.

### Event Logic

  -----------------------------------------------------------------------
  Event                   Detection               Action
  ----------------------- ----------------------- -----------------------
  Student enters          PA0 changes HIGH → LOW  Increment count
                          and its debounce        
                          interval has elapsed    

  Student leaves          PA1 changes HIGH → LOW  Decrement count if
                          and its debounce        above zero
                          interval has elapsed    

  Beam remains blocked    No new HIGH-to-LOW      No change
                          transition              

  Same sensor triggers    Debounce interval has   Ignore event
  within 500 ms           not elapsed             
  -----------------------------------------------------------------------

### Flow

``` mermaid
flowchart TD
    A([Start]) --> B[Configure PA0 and PA1 as inputs]
    B --> C[Initialize I2C and LCD]
    C --> D[Display initial count]
    D --> E[Read entry and exit sensors]
    E --> F{Entry: HIGH to LOW<br/>and debounce elapsed?}
    F -- Yes --> G[Increment count]
    F -- No --> H{Exit: HIGH to LOW<br/>and debounce elapsed?}
    G --> I[Update LCD]
    I --> H
    H -- Yes --> J{Count greater than zero?}
    J -- Yes --> K[Decrement count]
    J -- No --> L[Keep count at zero]
    K --> M[Update LCD]
    L --> M
    H -- No --> N[Save previous sensor states]
    M --> N
    N --> O[Wait 20 ms]
    O --> E
```

## Firmware

The firmware is intended to be maintained as an Arduino sketch (for
example, `src/SmartClassroomCounter.ino`). The key configuration values
are:

``` cpp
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

The main loop polls the sensors, detects falling edges, applies the
independent debounce timers, updates the count, and refreshes the LCD.
Keep the complete sketch in the repository alongside this README.

## Build and Upload

1.  Install the Arduino IDE.
2.  Install the STM32 MCU based boards package by STMicroelectronics
    (STM32duino).
3.  Install the `LiquidCrystal_I2C` library.
4.  Open the project sketch in the Arduino IDE.
5.  Select the appropriate STM32F1 / Blue Pill board configuration for
    the STM32F103C8T6.
6.  Connect the hardware according to the pin table.
7.  Upload the sketch using the programmer / upload method configured
    for the board.

The report lists an ST-Link V2 for programming and debugging, and USB
for power.

## Limitations

-   The entry and exit sensors must be positioned so that each detects
    traffic in its intended direction.
-   If one person crosses both beams, the count can increase and then
    decrease.
-   Two people passing the same sensor within 500 ms may be counted as
    one event.
-   Bright sunlight or dark clothing can affect IR detection.
-   The count is held in RAM and is lost on power-off or reset.
-   The system uses independent entry and exit sensors; it does not
    determine direction from the order of two sensors.
-   The firmware polls the sensors rather than using external
    interrupts.

## Future Improvements

-   Detect direction using the order in which two sensors are triggered.
-   Preserve the count across power loss using Flash or backup
    registers.
-   Use external interrupts instead of polling.
-   Add a reset button.
-   Add a buzzer alert when classroom capacity is reached.
-   Add wireless reporting and occupancy-based light or fan control.

## Applications

-   Classroom and seminar-hall occupancy display
-   Library, laboratory, office, and shop entrance counting
-   Occupancy-based automation of lights and fans

## Repository Structure

``` text
Smart-Classroom-Student-Counter/
├── README.md
└── src/
    └── SmartClassroomCounter.ino
```

## License

Add a license file if you intend to make this project available for
reuse. No license is specified in the project report.
