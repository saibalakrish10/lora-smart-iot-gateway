
#include <SPI.h>
#include <LoRa.h>
#include <DHT.h>

#define DHT_PIN 4
#define DHT_TYPE DHT11

#define LORA_SS   5
#define LORA_RST  14
#define LORA_DIO0 26

DHT dht(DHT_PIN, DHT_TYPE);
unsigned long packetID = 0;

void setup() {
  Serial.begin(115200);
  dht.begin();

  SPI.begin(18, 19, 23, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(433E6)) {
    Serial.println("LoRa initialization FAILED!");
    while (true) delay(1000);
  }

  LoRa.setSpreadingFactor(7);
  LoRa.setSignalBandwidth(125E3);
  LoRa.setCodingRate4(5);

  LoRa.setSyncWord(0x12);
  LoRa.enableCrc();

  Serial.println("LoRa transmitter ready");
}

void loop() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT11 read failed");
    delay(2000);
    return;
  }

  packetID++;

  String message = String(packetID) + "," +
                   String(temperature, 1) + "," +
                   String(humidity, 1);

  int started = LoRa.beginPacket();

if (started == 1) {
  LoRa.print(message);
  int result = LoRa.endPacket();

  Serial.println(result == 1
    ? "Radio transmission completed"
    : "Radio transmission FAILED");
} else {
  Serial.println("Radio busy or unable to start packet");
}

  Serial.print("TX packet ");
  Serial.print(packetID);
  Serial.print(": ");
  Serial.println(message);


  delay(2000);
}

