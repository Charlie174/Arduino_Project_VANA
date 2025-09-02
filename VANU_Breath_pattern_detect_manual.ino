#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BMP280.h>

// OLED display width and height
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const unsigned char mLogo [] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x80, 0x00, 0x00, 0x01, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xE0, 0x00, 0x00, 0x07, 0x00, 0x00,
  0xF0, 0x00, 0x00, 0x0F, 0x00, 0x00,
  0xF8, 0x00, 0x00, 0x1F, 0x00, 0x00,
  0xFC, 0x00, 0x00, 0x3F, 0x00, 0x00,
  0xFE, 0x00, 0x00, 0x7F, 0x00, 0x00,
  0xEF, 0x00, 0x00, 0xF7, 0x00, 0x00,
  0xC7, 0x80, 0x01, 0xE3, 0x00, 0x00,
  0xC3, 0xC0, 0x03, 0xC3, 0x00, 0x00,
  0xC1, 0xE0, 0x07, 0x83, 0x00, 0x00,
  0xC0, 0xF0, 0x0F, 0x03, 0x00, 0x00,
  0xC0, 0x78, 0x1E, 0x03, 0x00, 0x00,
  0xC0, 0x3C, 0x3C, 0x03, 0x00, 0x00,
  0xC0, 0x1E, 0x78, 0x03, 0x00, 0x00,
  0xC0, 0x0F, 0xF0, 0x03, 0x00, 0x00,
  0xC0, 0x07, 0xE0, 0x03, 0x00, 0x00,
  0xC0, 0x03, 0xC0, 0x03, 0x00, 0x00,
  0xC0, 0x01, 0x80, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00,
  0xC0, 0x00, 0x00, 0x03, 0x00, 0x00
};

const int buttonPin = 2;
const int nebulizer_in = 12;
const int led_sys = 8;
const int breath_in_led = 10;
const int breath_out_led = 9;


unsigned long pressTime = 0;
unsigned long releaseTime = 0;

bool lastButtonState = LOW;
bool buttonState = LOW;

int cycleCount = 0;
const int totalCycles = 4;

float inhaleDurations[totalCycles];
float exhaleDurations[totalCycles];

unsigned long inhaleTime = 0;
unsigned long exhaleTime = 0;

bool collectingData = true;

void setup() {
  pinMode(buttonPin, INPUT);
  pinMode(nebulizer_in, OUTPUT);
  pinMode(led_sys, OUTPUT);
  pinMode(breath_in_led, OUTPUT);
  pinMode(breath_out_led, OUTPUT);
  Serial.begin(9600);

 

  digitalWrite(breath_in_led, LOW);
  digitalWrite(breath_out_led, LOW);
  digitalWrite(nebulizer_in, LOW);

  // Start the display
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;); // Loop forever if OLED fails
  }

  delay(200);
  digitalWrite(led_sys, HIGH);
  delay(2000);
  digitalWrite(led_sys, LOW);


  display.clearDisplay();
  display.drawBitmap((SCREEN_WIDTH - 32) / 2, (SCREEN_HEIGHT - 32) / 2, mLogo, 32, 32, SSD1306_WHITE);
  display.display();
  delay(3000);

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 5);
  display.println("   V-PRO");
  display.setCursor(0, 28);
  display.print(" Nebulizer");
  display.display();
  delay(3000);
  display.clearDisplay();

  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Detect...");
  display.display();

  Serial.println("Press and release the button to simulate breathing...");
}

void loop() {
  // Phase 1: Detect breathing pattern for 4 cycles
  while (collectingData) {
    detectBreathPattern();
  }

  // Phase 2: Forever run LED based on detected pattern
  while (true) {
    runBreathingLED();
  }
}

void detectBreathPattern() {
  buttonState = digitalRead(buttonPin);

  // Detect press (inhale start)
  if (buttonState == HIGH && lastButtonState == LOW) {
    pressTime = millis();

    // Save exhale duration
    if (cycleCount > 0) {
      digitalWrite(breath_in_led, LOW);
      exhaleDurations[cycleCount - 1] = (pressTime - releaseTime) / 1000.0;
      Serial.print("Exhale time [s]: ");
      Serial.println(exhaleDurations[cycleCount - 1]);

      display.clearDisplay();
      display.setTextSize(1.9);
      display.setCursor(0, 0);
      display.println("Exhale:");
      display.setCursor(0, 10);
      display.print(exhaleDurations[cycleCount - 1]);
      display.print(" sec");
      display.display();
    }

    digitalWrite(breath_out_led, LOW);
    digitalWrite(breath_in_led, HIGH);
    
    digitalWrite(nebulizer_in, HIGH);
  }

  // Detect release (inhale end)
  if (buttonState == LOW && lastButtonState == HIGH) {
    
    releaseTime = millis();

    inhaleDurations[cycleCount] = (releaseTime - pressTime) / 1000.0;
    Serial.print("Inhale time [s]: ");
    Serial.println(inhaleDurations[cycleCount]);

    display.clearDisplay();
    display.setTextSize(1.9);
    display.setCursor(0, 0);
    display.println("Inhale:");
    display.setCursor(0, 10);
    display.print(inhaleDurations[cycleCount]);
    display.print(" sec");
    display.display();

    cycleCount++;

    if (cycleCount >= totalCycles) {
      collectingData = false;
      calculateBreathingPattern();
    }

    digitalWrite(breath_out_led, HIGH);
    digitalWrite(breath_in_led, LOW);

    digitalWrite(nebulizer_in, LOW);
  }

  lastButtonState = buttonState;
}

void calculateBreathingPattern() {
  float totalInhale = 0;
  float totalExhale = 0;

  for (int i = 0; i < totalCycles; i++) {
    totalInhale += inhaleDurations[i];
    totalExhale += exhaleDurations[i];
  }

  inhaleTime = (unsigned long)((totalInhale / totalCycles) * 1000);
  exhaleTime = (unsigned long)((totalExhale / totalCycles) * 1000);

  // Serial.println("Breathing pattern detected:");
  // Serial.print("Avg Inhale [ms]: "); Serial.println(inhaleTime);
  // Serial.print("Avg Exhale [ms]: "); Serial.println(exhaleTime);

  display.clearDisplay();
  display.setTextSize(1.9);
  display.setCursor(0, 0);
  display.println("Avg Inhale:");
  display.setCursor(0, 10);
  display.print(inhaleTime);
  display.print(" ms");

  display.setCursor(0, 30);
  display.println("Avg Exhale:");
  display.setCursor(0, 40);
  display.print(exhaleTime);
  display.print(" ms");

  display.display();
  delay(exhaleTime);
  display.clearDisplay();
}

void runBreathingLED() {
  digitalWrite(breath_out_led, LOW);
  digitalWrite(breath_in_led, HIGH);
  digitalWrite(nebulizer_in, HIGH);
  delay(inhaleTime);

  digitalWrite(breath_out_led, HIGH);
  digitalWrite(breath_in_led, LOW);
  digitalWrite(nebulizer_in, LOW);
  delay(exhaleTime);
}
