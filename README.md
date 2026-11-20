# Infinity Cube Project

## Hardware

- ESP32-WROOM-32 Development board ("ESP32 DEV MODULE")
- WS2812B Led strip

## Board software

| Name | Link | Info | Version |
| ---- | ---- | ---- | ------- |
| ESP32 package | https://espressif.github.io/arduino-esp32/package_esp32_index.json | For development board macros and hardware specs | 3.0.2 |
| CP210x VCP USB driver | <https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers?tab=downloads> | For serial to SPI driver. Pick "CP210x Windows Drivers" for Windows (not "Universal Windows") | - |

## Dependencies

| Library | Location | Install | Version |
| ------- | -------- | ------- | ------- |
| Adafruit neo pixel | - | - | - |
| FastLed | Arduino | Via library manager | 3.7.0 |
| FastFx | <https://github.com/gmoehrke/FastFX/releases/tag/v1.1.0> | Zip | 1.1.0 |
| FauxmoESP | Arduino | Via library manager | 3.4.0 |
| ESP Async WebServer (NOT THE FORK ESPASYNCWEBSERVER) | Arduino | Via library manager | 3.0.6 |
| AsyncTCP | Arduino | Via library manager | 1.1.4 |
| ESPAlexa | Arduino | Via library manager | 2.7.0 |
| ArduinoJson | Arduino | Via library manager | 7.1.0 |
