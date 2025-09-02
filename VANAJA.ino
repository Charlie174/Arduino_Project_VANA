#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BMP280.h>


#define sensor_in 17
#define solenoid_out 16

// OLED display width and height, in pixels
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1); // -1 means no reset pin
Adafruit_BMP280 bmp; 

bool is_breathing;
float pressure;
float temperature;
float offset = 58;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(solenoid_out, OUTPUT);
  pinMode(sensor_in, INPUT);
  Serial.print("starts");
  Serial.println("BMP280 Sensor Test");

  // Start the display
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // 0x3C is the default I2C address
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }

    // if (!bmp.begin(0x76)) { // Try 0x76 or 0x77 depending on your module
    // Serial.println("Could not find a valid BMP280 sensor, check wiring!");
    // while (1);
  // }

  // Optional: set sampling parameters
  bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,
                  Adafruit_BMP280::SAMPLING_X2,   // temperature
                  Adafruit_BMP280::SAMPLING_X16,  // pressure
                  Adafruit_BMP280::FILTER_X16,
                  Adafruit_BMP280::STANDBY_MS_500);


  // Clear the buffer
  display.clearDisplay();

  // Set text size and color
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  delay(1000); // Give time for the display to initialize

  // Display message
  display.println("I Miss you My love");
  delay(3000); // Give time for the display to initialize

  // Set cursor to top-left corner

  // Actually draw everything on the display
  display.display();
  display.clearDisplay();
}

void loop() {

  temperature = bmp.readTemperature();
  pressure = bmp.readPressure()-100500;
  display.clearDisplay();

  Serial.print("Temperature = ");
  Serial.print(temperature);
  display.setCursor(0, 0);
  display.println(temperature);
  display.display();
  Serial.println(" °C");

  Serial.print("Pressure = ");
  Serial.print(pressure); // Convert Pa to hPa
  display.setCursor(0, 21);
  display.println(pressure);
  display.display();
  Serial.println(" hPa");

  // Serial.print("Approx. Altitude = ");
  // Serial.print(bmp.readAltitude(1013.25)); // Adjust to your local sea level pressure
  // Serial.println(" m");

    // put your main code here, to run repeatedly:
  // it maybe analog reading value from brath in or out detection.
  int sensor_value = digitalRead(sensor_in);
  // crate that brath in or out depending on the range of value as
  // I am having push button as sensor input I am using digital 0, 1 for brath in
  // and brath out, You can change the function as you want.

  if (pressure - offset < 0) {
    is_breathing = true;
    digitalWrite(solenoid_out,1);
    display.setCursor(0, 42);
    display.println("Breath IN");
    display.display();
    Serial.println("Breath IN");
  } 
  else {
    is_breathing = false;
    digitalWrite(solenoid_out,0);
    display.setCursor(0, 42);
    display.println("Breath OUT");
    display.display();
    Serial.println("Breath OUT");
  }

  Serial.println();
  delay(100);



}
