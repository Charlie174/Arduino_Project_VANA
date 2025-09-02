#include <Wire.h>

String receivedData = "";
String responseData = "I Love You Too";

void setup() {
  Wire.begin(0x08);  // Slave address
  Wire.onReceive(receiveEvent);
  Wire.onRequest(requestEvent);
  Serial.begin(9600);
}

void loop() {
  // Nothing here. Wait for events
  delay(100);
}

void receiveEvent(int bytes) {
  receivedData = "";
  while (Wire.available()) {
    char c = Wire.read();
    receivedData += c;
  }
  Serial.print("Received from C2000: ");
  Serial.println(receivedData);
}

void requestEvent() {
  Serial.print("Sending to C2000: ");
  Serial.println(responseData);
  Wire.write(responseData.c_str()); // Send as bytes
}


