#include <math.h>

const int THERMISTOR_PIN = A1;
const int SERIES_RESISTOR = 100000; // 100kΩ
const float NOMINAL_RESISTANCE = 100000.0; // 100kΩ at 25°C
const float NOMINAL_TEMPERATURE = 25.0; // 25°C
const float B_COEFFICIENT = 3950.0;
const int ADC_RESOLUTION = 1023;
const float VCC = 5.0; // Supply voltage

void setup() {
  Serial.begin(9600);
}

void loop() {
  int adcValue = analogRead(THERMISTOR_PIN);
  float voltage = adcValue * VCC / ADC_RESOLUTION;

  if (voltage <= 0.01 || voltage >= 4.99) {
    Serial.println("Voltage out of range. Check wiring.");
    delay(1000);
    return;
  }

  float resistance = 100000 - (SERIES_RESISTOR * ((VCC / voltage) - 1.0));

  float steinhart = resistance / NOMINAL_RESISTANCE;
  steinhart = log(steinhart);
  steinhart /= B_COEFFICIENT;
  steinhart += 1.0 / (NOMINAL_TEMPERATURE + 273.15);
  steinhart = 1.0 / steinhart;
  steinhart -= 273.15;

  Serial.print("ADC: ");
  Serial.print(adcValue);
  Serial.print(" | Voltage: ");
  Serial.print(voltage, 3);
  Serial.print(" V | Resistance: ");
  Serial.print(resistance-120000, 1);
  Serial.print(" Ω | Temp: ");
  Serial.print(steinhart, 2);
  Serial.println(" °C");

  delay(1000);
}