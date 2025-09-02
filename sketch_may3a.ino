#include <SPI.h>

#define PIN_MISO 19
#define PIN_MOSI 23
#define PIN_SCK  16
#define PIN_CS   15  // Chip Select (Slave Select)

const uint32_t spiFreq = 1000000;  // 1 MHz
SPIClass *vspi = NULL;

void setup() {
  Serial.begin(115200);

  // Setup SPI bus
  vspi = new SPIClass(VSPI);  // Use VSPI
  vspi->begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_CS);  // SCK, MISO, MOSI, SS

  pinMode(PIN_CS, OUTPUT);
  digitalWrite(PIN_CS, HIGH);  // Deselect slave

  Serial.println("ESP32 SPI Master Initialized");
}

void loop() {
  const int len = 10;
  uint8_t recvBuffer[len];

  digitalWrite(PIN_CS, LOW);  // Select slave

  for (int i = 0; i < len; i++) {
    recvBuffer[i] = vspi->transfer(0x00);  // Send dummy byte to receive
  }

  digitalWrite(PIN_CS, HIGH);  // Deselect slave

  Serial.print("Received: ");
  for (int i = 0; i < len; i++) {
    Serial.printf("0x%02X ", recvBuffer[i]);
  }
  Serial.println();

  delay(1000);  // Wait before next transfer
}
