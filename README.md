# OceanRemote — Arduino & PlatformIO IoT Helper Library

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Check Safe GPIO Wiring](https://img.shields.io/badge/OceanRemote-Check%20Safe%20GPIO%20Pins-0ea5e9)](https://oceanremote.net/tools/gpio-pin-checker/)
[![Flash in Browser / Android OTG](https://img.shields.io/badge/WebUSB-Flash%20in%20Browser-10b981)](https://oceanremote.net/tools/esp-web-flasher/)

Lightweight, non-blocking C++ helper library for **ESP32 (S2/S3/C3/C6), ESP8266, Arduino (Uno/Nano/Mega), and Raspberry Pi Pico (RP2040)**.

Built as the open-source device companion to [OceanRemote](https://oceanremote.net/):

- **[Safe GPIO & Boot-Pin Conflict Checker (192 Boards / 400+ Components)](https://oceanremote.net/tools/gpio-pin-checker/)** — Catch ESP32 ADC2 + Wi-Fi conflicts, SPI flash pins, input-only GPIOs, and ESP8266 relay boot-chatter pins before soldering.
- **[Browser & Android OTG WebUSB Firmware Flasher](https://oceanremote.net/tools/esp-web-flasher/)** — Flash `.bin` firmware and inspect serial JSON output from Desktop Chrome/Edge or Android Chrome over USB OTG.
- **[245 Board x Sensor Wiring Guides](https://oceanremote.net/wiring/)** — Ready-to-wire pinouts, pull-up values, and voltage notes.

## Quick Start

~~~cpp
#include <OceanRemote.h>

OceanRemoteNode node("cold-room-01");
OceanRemoteTimer reportTimer(5000);

void setup() {
  Serial.begin(115200);
  node.begin(Serial, "1.0.0");
}

void loop() {
  if (reportTimer.ready()) {
    float tempC = 4.25;
    node.clearMetrics();
    node.addMetric("temp_c", tempC, 2);
    node.addStatus("alarm", OceanRemoteNode::inRange(tempC, 2.0, 8.0) ? "normal" : "excursion");
    node.publishSerial();
  }
}
~~~

## Installation

- **PlatformIO (`platformio.ini`):** `lib_deps = AdminOceanremote/OceanRemote@^1.0.0`
- **Arduino IDE:** Search **`OceanRemote`** in **Library Manager** or install as `.ZIP` and open **File -> Examples -> OceanRemote**.

## License

MIT (c) [OceanRemote](https://oceanremote.net)
