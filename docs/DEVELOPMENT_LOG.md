# Development log

This log summarizes the work requested by the project owner and the implementation decisions made during the project conversation.

1. The owner described a two-board setup: ESP1 is the transmitter, ESP2 is the receiver, and each board has its own LoRa module. The owner reported checking the wiring twice.
2. The transmitter was configured to read DHT11 values on GPIO4 and send a comma-separated packet ID, temperature, and humidity every two seconds.
3. The receiver was configured for matching radio parameters, bounded packet parsing, and readable serial output. Arduino IDE compilation and upload were verified; valid packet IDs and sensor readings appeared in the receiver serial monitor.
4. An I2C OLED was added to ESP2 using SDA=GPIO21, SCL=GPIO22, 3.3 V, and GND. The display was refined to a compact four-row style with heart accents, packet ID, temperature, and humidity; the radio heading and RSSI were removed from the OLED.
5. A responsive browser dashboard was built with a clearly labelled preview state, temperature/humidity history, packet count and ID, recent packets, and a Web Serial connection to the RX ESP32. It intentionally does not show RSSI.
6. The repository was organized for sharing with sketches, dashboard, wiring notes, context, and the supplied hardware photos.

The project owner provided hardware context, connection details, requirements, and feedback. Firmware and dashboard code were developed collaboratively with an AI coding assistant at the owner's direction.
