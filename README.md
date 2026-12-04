# Digital Reef Aquarium

**Version 1.0**

A virtual aquarium powered by an ESP8266 microcontroller. The ESP8266 creates its own Wi-Fi network and hosts an interactive aquarium that can be accessed through a phone or computer browser.

## Features

- ESP8266-powered Wi-Fi access point.
- Browser-based virtual aquarium.
- Animated fish and underwater environment.
- Six fish species.
- Add fish, with a maximum of 20.
- Feed fish interaction.
- Day and night mode.
- Reset aquarium option.
- Browser-based aquarium settings persistence using local storage.

## Hardware

- ESP8266 development board.
- USB cable and suitable power supply.
- Computer with Arduino IDE.

## Getting Started

### 1. Upload the code

1. Open `DigitalReef.ino` in Arduino IDE.
2. Select **Generic ESP8266 Module**.
3. Configure the board settings to match the project:
   - Flash Size: `4MB (FS:2MB OTA:~1019KB)`
   - Upload Speed: `115200`
4. Connect your ESP8266.
5. Compile and upload the sketch.

### 2. Connect to the aquarium

After the ESP8266 starts:

- Wi-Fi Network: `Digital-Reef`
- Password: `reef12345`
- Aquarium Address: `http://192.168.4.1`

Connect your phone or computer to the aquarium's Wi-Fi network and open the address in a browser.

## Version History

### Version 1.0
Initial working release.

- Established ESP8266 Wi-Fi access point.
- Created browser-based aquarium interface.
- Added animated fish and aquarium environment.
- Added feeding and fish management.
- Added day/night mode.
- Added browser local storage for aquarium preferences and fish.

## Project Goals

The goal of Digital Reef Aquarium is to build an interactive virtual aquarium using inexpensive microcontrollers and web technologies, with room for future hardware and software improvements.

## License

License not yet specified.
