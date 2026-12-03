# LoRa Smart IoT Gateway

**Full project title:** Development of a LoRa-Enabled Smart IoT Gateway for Wireless Communication with Antenna Performance Analysis

A two-node ESP32 demonstration: ESP1 reads a DHT11 sensor and sends temperature/humidity packets over a 433 MHz LoRa link. ESP2 receives the packets, updates a small I2C OLED, and streams readings over USB serial. The included browser dashboard can read that serial stream.

## Project owner and credits

**Project owner and hardware builder:** Sai Bala Krish S (GitHub: saibalakrish10)

The project owner supplied and assembled the hardware, checked the wiring, defined the display/dashboard requirements, and directed validation. Firmware and dashboard source in this repository were developed collaboratively with an AI coding assistant under the project owner's direction.

## Repository map

- firmware/esp1/esp1.ino - ESP1 transmitter with DHT11 and LoRa.
- firmware/esp2/esp2.ino - ESP2 receiver, LoRa parser, OLED display, and serial output.
- dashboard/index.html - responsive live dashboard with Web Serial support.
- docs/WIRING.md - pin mapping and setup instructions.
- docs/PROJECT_CONTEXT.md - architecture and scope notes from the capstone report.
- docs/DEVELOPMENT_LOG.md - project progression and implementation notes.
- docs/hardware/ - supplied prototype and module photos.

## Hardware and radio settings

Both ESP32 boards use SPI pins SCK=18, MISO=19, MOSI=23, NSS=5, RESET=14, DIO0=26. Both LoRa radios are configured for 433 MHz, SF7, 125 kHz bandwidth, coding rate 4/5, sync word 0x12, and CRC. ESP1's DHT11 data pin is GPIO4. ESP2 OLED wiring is SDA=GPIO21, SCL=GPIO22, powered from 3.3 V.

## Use the dashboard

1. Flash firmware/esp1/esp1.ino to ESP1 and firmware/esp2/esp2.ino to ESP2 using Arduino IDE.
2. Connect ESP2 to the computer with USB.
3. Open dashboard/index.html in a current desktop Chrome or Edge browser.
4. Close Arduino IDE's Serial Monitor for ESP2, then click Connect RX ESP32 and select the RX board's serial port.
5. The dashboard opens the port at 115200 baud and updates as packets arrive. Its initial preview readings are illustrative only; live packets replace them after connection.

The dashboard reads ESP2's USB serial output. This repository version does not implement a Wi-Fi/API server or phone-hotspot backhaul in firmware.

## Validation notes

The receiver sketch compiled and uploaded through Arduino IDE, and the serial monitor showed valid packets after upload. The current radio setup receives packets from the transmitter; its metrics are a bench demonstration, not a certified range or regulatory assessment. Check local frequency, power, antenna, and duty-cycle requirements before operation.

See [wiring and setup](docs/WIRING.md), [project context](docs/PROJECT_CONTEXT.md), and [development log](docs/DEVELOPMENT_LOG.md).
