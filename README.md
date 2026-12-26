# ESP32 Door Counter

An embedded systems project that detects door openings using an ESP32 and a magnetic reed switch. The current door status and opening count are displayed on an OLED screen.

## Features

- Real-time door status detection
- Automatic door opening counter
- 128×64 OLED display
- Persistent counter storage in ESP32 flash memory
- Software debouncing using `millis()`
- Non-blocking timing without `delay()`
- Counter reset by holding the BOOT button for 2 seconds
- Counter recovery after power loss
- Serial monitoring for debugging

## Hardware Components

- ESP32 DOIT DEVKIT V1
- SSD1306 OLED display (128×64, I2C)
- Magnetic reed switch
- Magnet
- Breadboards
- Jumper wires
- USB cable

## Wiring

| Component | Pin | ESP32 |
|---|---|---|
| OLED | VCC | 3.3V |
| OLED | GND | GND |
| OLED | SDA | GPIO 21 |
| OLED | SCL | GPIO 22 |
| Reed switch | Wire 1 | GPIO 23 |
| Reed switch | Wire 2 | GND |
| BOOT button | Built-in | GPIO 0 |

OLED I2C address: `0x3C`

Both the reed switch and the BOOT button use internal pull-up resistors (`INPUT_PULLUP`).

## Software and Technologies

- C++
- Arduino Framework
- PlatformIO
- Visual Studio Code
- Adafruit GFX Library
- Adafruit SSD1306 Library
- ESP32 Preferences Library
- I2C communication

## How It Works

The magnetic reed switch detects whether the door is open or closed. When the door transitions from closed to open, the counter increases by one.

A software debounce interval of 50 milliseconds filters unstable sensor readings to reduce incorrect counts.

The counter is stored in the ESP32's non-volatile memory, allowing it to retain its saved value after a restart or power loss.

The OLED display is updated whenever the door status or counter changes.

## Installation

1. Clone this repository.
2. Open the project in Visual Studio Code with PlatformIO installed.
3. Connect the hardware according to the wiring table while the ESP32 is disconnected from power.
4. Connect the ESP32 to your computer via USB.
5. Build and upload the firmware using PlatformIO.
6. Optionally, open the Serial Monitor at 115200 baud for debugging.

## Usage

- Open the door to increase the counter.
- Close the door to update the displayed status.
- Hold the BOOT button for 2 seconds to reset the counter.
- Press the EN button to restart the ESP32 without losing the saved count.

**Important:** Do not hold the BOOT button while powering on or restarting the ESP32, as this may activate the firmware download mode.

## Learning Objectives

This project was developed to gain practical experience in:

- C++ programming
- Embedded systems programming
- Hardware and software integration
- Digital input processing
- State management
- Software debouncing
- Non-blocking timing
- Persistent data storage
- Code refactoring
- Git and GitHub version control

## Future Improvements

- Custom protective enclosure
- Battery-powered operation
- Wireless monitoring via Wi-Fi
- Door opening history with timestamps
- Power consumption optimization

## Development Note

This is a personal learning project developed during my first semester as a Computer Science student at FH Aachen, with AI-assisted programming and debugging.

## Author

**Amirhosein**

Computer Science Student — FH Aachen, Germany
