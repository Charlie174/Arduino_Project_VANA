#include <SPI.h>

// Pin Definitions for UNO (fixed SPI pins)
#define SPI_SS 10  // Chip Select (Slave Select) - manual control

// SPI settings: 1 MHz, MSB first, Mode 0
SPISettings spiSettings(1000000, MSBFIRST, SPI_MODE0);

// Data to send (each set triggered by a digital input pin)
char dataToSend[] = "I Love You My Sweet Heart....";
char dataToSend1[] = "01:150:88:";
char dataToSend2[] = "02:150:88:";
char dataToSend3[] = "03:250:64:";
char dataToSend4[] = "04:200:74:";
char dataToSend5[] = "05:150:84:";
char dataToSend6[] = "06:250:44:";

char dataToReceive[50];

void setup() {
  Serial.begin(115200);
  SPI.begin();
  
  pinMode(SPI_SS, OUTPUT);
  digitalWrite(SPI_SS, HIGH); // Deselect slave

  // Set button pins
  for (int pin = 2; pin <= 8; pin++) {
    pinMode(pin, INPUT);
  }

  Serial.println("SPI Master Initialized for Arduino UNO.");
}

void sendData(char* data) {
  SPI.beginTransaction(spiSettings);
  digitalWrite(SPI_SS, LOW);

  int len = strlen(data);
  for (int i = 0; i < len; i++) {
    dataToReceive[i] = SPI.transfer(data[i]);
    delayMicroseconds(10);
  }

  digitalWrite(SPI_SS, HIGH);
  SPI.endTransaction();
  delay(500);
}

void loop() {
  int x1 = digitalRead(2);  // corresponds to 12
  int x2 = digitalRead(3);  // corresponds to 14
  int x3 = digitalRead(4);  // corresponds to 27
  int x4 = digitalRead(5);  // corresponds to 26
  int x5 = digitalRead(6);  // corresponds to 25
  int x6 = digitalRead(7);  // corresponds to 33
  int y  = digitalRead(8);  // corresponds to 32

  if (x1 == 1) sendData(dataToSend);
  // if (x2 == 1) sendData(dataToSend2);
  // if (x3 == 1) sendData(dataToSend3);
  // if (x4 == 1) sendData(dataToSend4);
  // if (x5 == 1) sendData(dataToSend5);
  // if (x6 == 1) sendData(dataToSend6);

  if (y == 1) {
    for (int i = 0; i < sizeof(dataToReceive); i++) {
      if (dataToReceive[i] == '\0') break;
      Serial.print(dataToReceive[i]);
      delay(100);
    }
    Serial.println();
  }

  delay(1000);
}
