# Wiring and setup

Use the board pin labels and module silk-screen labels. All grounds must be common within each node.

## ESP1: transmitter

| Connection | ESP32 pin |
|---|---:|
| DHT11 DATA | GPIO4 |
| DHT11 VCC | 3.3 V |
| DHT11 GND | GND |
| Ra-02 NSS / CS | GPIO5 |
| Ra-02 SCK | GPIO18 |
| Ra-02 MISO | GPIO19 |
| Ra-02 MOSI | GPIO23 |
| Ra-02 RESET | GPIO14 |
| Ra-02 DIO0 | GPIO26 |
| Ra-02 VCC | 3.3 V |
| Ra-02 GND | GND |

## ESP2: receiver and OLED

| Connection | ESP32 pin |
|---|---:|
| Ra-02 NSS / CS | GPIO5 |
| Ra-02 SCK | GPIO18 |
| Ra-02 MISO | GPIO19 |
| Ra-02 MOSI | GPIO23 |
| Ra-02 RESET | GPIO14 |
| Ra-02 DIO0 | GPIO26 |
| Ra-02 VCC | 3.3 V |
| Ra-02 GND | GND |
| OLED SDA | GPIO21 |
| OLED SCL | GPIO22 |
| OLED VCC | 3.3 V |
| OLED GND | GND |

## Software settings

- Both radios: 433 MHz, spreading factor 7, 125 kHz bandwidth, coding rate 4/5, sync word 0x12, CRC enabled.
- OLED driver: SSD1306-compatible 128x64 I2C; receiver probes I2C addresses 0x3C and 0x3D.
- Serial monitor/dashboard: 115200 baud.
- Payload: packet_id,temperature,humidity.

Before transmission, connect an antenna suitable for the exact radio module and observe applicable local radio rules.
