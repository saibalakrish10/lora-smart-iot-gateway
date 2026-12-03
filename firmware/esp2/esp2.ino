#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include <stdio.h>
#include <string.h>

#define LORA_SS 5
#define LORA_RST 14
#define LORA_DIO0 26
#define OLED_SDA 21
#define OLED_SCL 22

const int MAX_PACKET_BYTES = 64;
const uint32_t font5x3[] = {
  0x25755,0x65656,0x34443,0x65556,0x74647,0x74644,0x34553,
  0x55755,0x72227,0x11152,0x55655,0x44447,0x57755,0x57775,
  0x25552,0x65644,0x25573,0x65655,0x34216,0x72222,0x55557,
  0x55552,0x55775,0x55255,0x55222,0x71247,
  0x75557,0x26227,0x61247,0x61216,0x55711,0x74616,0x34753,
  0x71222,0x25252,0x35716,
  0x57575,0x02020,0x00002,0x00700,0x51245
};
uint8_t oledAddr = 0;
bool oledReady = false;
uint8_t frame[1024];

void cmd(uint8_t c) {
  Wire.beginTransmission(oledAddr);
  Wire.write(0x00);
  Wire.write(c);
  Wire.endTransmission();
}

void initOLED(uint8_t addr) {
  oledAddr = addr;
  const uint8_t init[] = {0xAE,0xD5,0x80,0xA8,0x3F,0xD3,0x00,0x40,
    0x8D,0x14,0x20,0x00,0xA1,0xC8,0xDA,0x12,0x81,0x7F,0xD9,0xF1,
    0xDB,0x40,0xA4,0xA6,0x2E,0xAF};
  for (uint8_t i=0; i<sizeof(init); i++) cmd(init[i]);
}

void flushOLED() {
  cmd(0x21); cmd(0); cmd(127);
  cmd(0x22); cmd(0); cmd(7);
  for (int off=0; off<1024; off+=16) {
    Wire.beginTransmission(oledAddr);
    Wire.write(0x40);
    for (int i=0; i<16; i++) Wire.write(frame[off+i]);
    Wire.endTransmission();
  }
}

void pixel(int x,int y) {
  if(x>=0&&x<128&&y>=0&&y<64)
    frame[x+(y/8)*128] |= (1<<(y&7));
}

uint32_t glyph(char c) {
  if(c>='a'&&c<='z') c-=32;
  int i=-1;
  if(c>='A'&&c<='Z') i=c-'A';
  else if(c>='0'&&c<='9') i=26+c-'0';
  else if(c=='#') i=36;
  else if(c==':') i=37;
  else if(c=='.') i=38;
  else if(c=='-') i=39;
  else if(c=='%') i=40;
  return i<0 ? 0 : font5x3[i];
}

void text(int x,int y,const char *s) {
  while(*s && x<128) {
    uint32_t g=glyph(*s++);
    for(int r=0;r<5;r++) {
      uint8_t bits=(g>>(16-r*4))&7;
      for(int col=0;col<3;col++) if(bits&(4>>col))
        for(int dx=0;dx<2;dx++) for(int dy=0;dy<2;dy++)
          pixel(x+col*2+dx,y+r*2+dy);
    }
    x+=8;
  }
}

void centeredText(int y,const char *s) {
  int x=(128-(int)strlen(s)*8)/2;
  text(x,y,s);
}

void heart(int x,int y) {
  const uint8_t rows[5]={0x0A,0x1F,0x1F,0x0E,0x04};
  for(int r=0;r<5;r++)
    for(int c=0;c<5;c++)
      if(rows[r]&(0x10>>c)) pixel(x+c,y+r);
}

void showScreen(const char *title,const char *line2,
                const char *line3,const char *line4) {
  if(!oledReady) return;
  memset(frame,0,sizeof(frame));
  heart(7,4);
  heart(116,4);
  centeredText(2,title);
  centeredText(17,line2);
  centeredText(32,line3);
  centeredText(47,line4);
  flushOLED();
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Wire.begin(OLED_SDA,OLED_SCL);
  Wire.setClock(100000);
  Wire.beginTransmission(0x3C);
  if(Wire.endTransmission()==0) {
    initOLED(0x3C);
    oledReady=true;
  } else {
    Wire.beginTransmission(0x3D);
    if(Wire.endTransmission()==0) {
      initOLED(0x3D);
      oledReady=true;
    }
  }

  if(oledReady) {
    showScreen("WAITING FOR","","","");
    Serial.print("OLED found at 0x");
    Serial.println(oledAddr,HEX);
  } else {
    Serial.println("OLED not found at 0x3C/0x3D; LoRa will continue.");
  }

  SPI.begin(18,19,23,LORA_SS);
  LoRa.setPins(LORA_SS,LORA_RST,LORA_DIO0);
  if(!LoRa.begin(433E6)) {
    Serial.println("LoRa initialization FAILED!");
    showScreen("RADIO ERROR","","","");
    while(true) delay(1000);
  }

  LoRa.setSpreadingFactor(7);
  LoRa.setSignalBandwidth(125E3);
  LoRa.setCodingRate4(5);
  LoRa.setSyncWord(0x12);
  LoRa.enableCrc();
  Serial.println("LoRa receiver ready. Waiting for packets...");
  showScreen("WAITING FOR","","","");
}

void loop() {
  int packetSize=LoRa.parsePacket();
  if(packetSize>0) {
    if(packetSize>MAX_PACKET_BYTES) {
      Serial.print("Rejected oversized packet: ");
      Serial.println(packetSize);
      showScreen("TOO LARGE","","","");
      for(int i=0;i<packetSize;i++) {
        if(!LoRa.available()) break;
        (void)LoRa.read();
      }
    } else {
      char payload[MAX_PACKET_BYTES+1];
      int n=0;
      while(LoRa.available()&&n<MAX_PACKET_BYTES) {
        int v=LoRa.read();
        if(v<0) break;
        payload[n++]=(char)v;
      }
      payload[n]='\0';

      unsigned long id;
      float temp,humidity;
      char extra;
      int fields=sscanf(payload,"%lu,%f,%f%c",&id,&temp,&humidity,&extra);

      if(fields==3) {
        int rssi=LoRa.packetRssi();
        char line2[22],line3[22],line4[22];
        snprintf(line2,sizeof(line2),"ID:%lu",id);
        snprintf(line3,sizeof(line3),"T:%.1fC",temp);
        snprintf(line4,sizeof(line4),"H:%.1f%%",humidity);

        Serial.print("RX #");
        Serial.print(id);
        Serial.print(" | ");
        Serial.print(temp,1);
        Serial.print(" C, ");
        Serial.print(humidity,1);
        Serial.print(" %RH | RSSI: ");
        Serial.print(rssi);
        Serial.print(" dBm | bytes: ");
        Serial.println(packetSize);

        showScreen("GOT PACKET",line2,line3,line4);
      } else {
        Serial.print("Malformed packet (");
        Serial.print(packetSize);
        Serial.println(" bytes); ignored");
        showScreen("BAD PACKET","IGNORED","","");
      }
    }
  }

  static unsigned long lastPrint=0;
  if(millis()-lastPrint>=2000) {
    lastPrint=millis();
    Serial.print("Listening; current RSSI: ");
    Serial.print(LoRa.rssi());
    Serial.println(" dBm");
  }
}
