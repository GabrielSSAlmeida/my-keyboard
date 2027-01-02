# My Keyboard - ESP32-S3 MACROPAD

A 3x3 USB MACROPAD built with **ESP-IDF** framework and the **Seeed Studio XIAO ESP32-S3 Sense**, using USB HID to emulate a keyboard.

The device uses a 3x3 matrix of mechanical switches to detect key presses and communicates with a host computer through USB HID (Human Interface Device), allowing it to act as a standard keyboard. USB HID functionality is implemented using TinyUSB through the ESP-IDF component ecosystem.

The project is also an opportunity to explore embedded systems development with ESP-IDF, GPIO configuration, matrix scanning, and USB HID communication.

## Hardware

- **Microcontroller:** Seeed Studio XIAO ESP32-S3 Sense
- **Switches:** 3x3 matrix (9 keys)
- **Communication:** USB
- **Interface:** USB HID Keyboard

## Changelog

### v1.1

- Added a per-key debounce algorithm.
- Started the README and the Changelog.

### v1.0 - Initial Release

- Implemented polling-based scanning of the 3x3 keyboard matrix.
- Configured matrix GPIOs in open-drain mode.
- Enabled pull-up resistors for switch state detection.
- Established the initial firmware structure using ESP-IDF.

## License

This project is currently under development.