# ESP32 8-Relay Web Control

A simple and practical ESP32 project for controlling 8 relays through a local Wi-Fi web interface.

This project is suitable for home automation experiments, relay control systems, and basic IoT applications.

## Features

- Control 8 relays independently
- Local web interface
- Works with ESP32 boards
- Simple Arduino IDE setup
- Clean and readable code
- Relay state feedback on the web page
- Active LOW relay logic support

## Hardware Required

- ESP32 development board
- 8-channel relay module
- 5V power supply for relay module
- Jumper wires
- Optional external load for testing

## Default Relay Pins

| Relay | ESP32 GPIO |
|------:|-----------:|
| 1 | GPIO 2 |
| 2 | GPIO 4 |
| 3 | GPIO 5 |
| 4 | GPIO 18 |
| 5 | GPIO 19 |
| 6 | GPIO 21 |
| 7 | GPIO 22 |
| 8 | GPIO 23 |

You can change the pins inside the code:

```cpp
const int relayPins[8] = {2, 4, 5, 18, 19, 21, 22, 23};
```

## Wi-Fi Configuration

Open `src/esp32_8_relay_web_control.ino` and edit:

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
```

After uploading, open the Serial Monitor at `115200` baud to see the ESP32 IP address.

## Relay Logic

Most relay modules for Arduino and ESP32 are active LOW.

That means:

- `LOW` = relay ON
- `HIGH` = relay OFF

This project uses active LOW logic by default.

If your relay module is active HIGH, change this line:

```cpp
const bool RELAY_ACTIVE_LOW = true;
```

to:

```cpp
const bool RELAY_ACTIVE_LOW = false;
```

## How to Upload

1. Install Arduino IDE.
2. Install ESP32 board support.
3. Open the `.ino` file from the `src` folder.
4. Select your ESP32 board.
5. Enter your Wi-Fi name and password.
6. Upload the code.
7. Open Serial Monitor.
8. Copy the shown IP address into your browser.

## Repository Structure

```text
esp32-8-relay-web-control/
│
├── src/
│   └── esp32_8_relay_web_control.ino
│
├── README.md
├── LICENSE
└── .gitignore
```

## Safety Notes

This project can be connected to electrical devices through relays. If you are switching AC loads, make sure the wiring is done safely and properly. Use isolated relay modules, proper enclosures, fuses, and safe electrical practices.

## License

This project is released under the MIT License.
