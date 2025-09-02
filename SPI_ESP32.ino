#include <SPI.h>

//
//  ESP_32 as a master
//


// Pin Definitions
#define SPI_CLK 16   // SPI Clock (SCK)
#define SPI_MISO 19  // SPI MISO (Master In Slave Out)
#define SPI_MOSI 23  // SPI MOSI (Master Out Slave In)
#define SPI_SS 15    // SPI Chip Select (SS)

// byte dataToSend[16] = {
//   0x00, 0x01, 0x02, 0x03,
//   0x04, 0x05, 0x06, 0x07,
//   0x08, 0x09, 0x0A, 0x0B,
//   0x0C, 0x0D, 0x0E, 0x0F
// };

SPISettings spiSettings(1000000, MSBFIRST, SPI_MODE0);

// byte dataToSend[16] = {
//   1, 2, 3, 4,
//   5, 6, 7, 8,
//   9, 10, 11, 12,
//   13, 14, 15, 16
// };

byte x = 9;

void setup() {
  // Start Serial Monitor
  Serial.begin(9600);

  // Set up the SPI interface
  SPI.begin(SPI_CLK, SPI_MISO, SPI_MOSI, SPI_SS);                   // Initialize with custom pins
  // SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));  // Set clock speed to 1 MHz, MSB first, Mode 0

  pinMode(SPI_SS, OUTPUT);
  digitalWrite(SPI_SS, HIGH);  // Make sure CS is inactive initially

  Serial.println("SPI Master Communication Initialized.");
}

void loop() {
  SPI.beginTransaction(spiSettings);
  digitalWrite(SPI_SS, LOW);  // Select slave

  byte received = SPI.transfer(x);

  // for (int i = 0; i < 16; i++) {
  //   byte received = SPI.transfer(dataToSend[i]);

  //   // Serial.print("Sent: 0x");
  //   // if (dataToSend[i] < 0x10) Serial.print("0");
  //   // Serial.print(dataToSend[i], HEX);

  //   // Serial.print(" | Received: 0x");
  //   // if (received < 0x10) Serial.print("0");
  //   // Serial.println(received, HEX);

  //   delayMicroseconds(10);  // Optional delay between bytes
  // }

  
  // Serial.print(received);

  digitalWrite(SPI_SS, HIGH);  // Deselect slave
  SPI.endTransaction();
  delay(1000);  // Wait before sending again
}






// //
// //  ESP_32 as a slave
// //


// #include <ESP32SPISlave.h>

// ESP32SPISlave slave;

// uint8_t recvBuffer[32];
// uint8_t sendBuffer[32];

// void setup() {
//   Serial.begin(115200);
//   delay(1000);

//   // Fill slave TX buffer with initial data
//   for (int i = 0; i < sizeof(sendBuffer); ++i) {
//     sendBuffer[i] = i + 1;
//   }

//   // Begin SPI slave with pin mappings (can match your wiring)
//   slave.begin(VSPI,      // Use VSPI (HSPI also supported)
//               19,        // MISO
//               23,        // MOSI
//               18,        // SCLK
//               5          // CS
//   );

//   // Set buffers
//   slave.setDataMode(SPI_MODE0); // CPOL = 0, CPHA = 0
//   slave.setTransactionSize(sizeof(sendBuffer));
//   slave.setBuffers(sendBuffer, recvBuffer, sizeof(sendBuffer));
// }

// void loop() {
//   // Check if transfer occurred
//   if (slave.available()) {
//     Serial.print("Received: ");
//     for (int i = 0; i < slave.getReadLength(); ++i) {
//       Serial.print(recvBuffer[i], HEX);
//       Serial.print(" ");
//       sendBuffer[i] = recvBuffer[i] + 1; // Prepare next response
//     }
//     Serial.println();
//   }
// }
