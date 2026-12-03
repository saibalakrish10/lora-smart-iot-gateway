# Project context

## Title and aim

**Development of a LoRa-Enabled Smart IoT Gateway for Wireless Communication with Antenna Performance Analysis**

The capstone report describes a DHT11 sensor node communicating with an ESP32 gateway over a 433 MHz SX1278/SX1278-compatible LoRa point-to-point link, with OLED and browser monitoring.

## Implemented in this repository

- ESP1 samples DHT11 temperature and humidity and transmits id,temp,humidity.
- ESP2 receives and validates packets, displays packet ID and readings on an OLED, and prints a readable serial line.
- The dashboard uses the browser Web Serial API to read ESP2 over USB at 115200 baud.

## Scope distinction

The supplied report also describes a broader Wi-Fi/API and phone-hotspot backhaul architecture. The firmware and dashboard in this repository use USB serial for dashboard data and do not currently implement that Wi-Fi/API/backhaul portion. No live throughput, packet-loss, or internet metrics are fabricated in the dashboard.
