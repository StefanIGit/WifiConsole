/*
 * Rotary Encoder Test Program - Fixed Version
 *
 * This program tests a 5-pin rotary encoder (SW, GND, A, GND, B)
 * - Turn encoder: Increments/decrements counter
 * - Push encoder: Resets counter to 0
 * - Display shows current counter value
 *
 * Hardware:
 * - LOLIN32 Lite
 * - 5-pin Rotary Encoder
 * - 128x64 OLED Display (SSD1306, configurable)
 */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Pin definitions
const int encoderPinA = 12;    // GPIO12 - Encoder A pin
const int encoderPinB = 13;    // GPIO13 - Encoder B pin
const int encoderPinSW = 14;   // GPIO14 - Encoder switch pin
const int displaySDA = 23;     // GPIO23 - I2C SDA
const int displaySCL = 19;     // GPIO19 - I2C SCL

// Display configuration
const int displayWidth = 128;
const int displayHeight = 64;
Adafruit_SSD1306 display(displayWidth, displayHeight, &Wire, -1);

// Encoder variables (not volatile, we'll read them in main loop)
int encoderCount = 0;
int lastEncoderA = HIGH;
int lastEncoderB = HIGH;
unsigned long lastEncoderTime = 0;
const unsigned long encoderDebounce = 5; // 5ms debounce

// Button variables
bool lastButtonState = HIGH;
unsigned long lastButtonTime = 0;
const unsigned long buttonDebounce = 200; // 200ms debounce

// Function prototypes
void updateDisplay();
void checkEncoder();
void checkButton();

void setup() {
  Serial.begin(115200);
  Serial.println("\n=== Rotary Encoder Test Program - Fixed ===");

  // Initialize I2C with custom pins
  Wire.begin(displaySDA, displaySCL);

  // Initialize display
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    for (;;);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.println("Encoder Test v2");
  display.println("Turn: +/- count");
  display.println("Push: reset");
  display.display();

  delay(2000);

  // Setup encoder pins with pull-ups
  pinMode(encoderPinA, INPUT_PULLUP);
  pinMode(encoderPinB, INPUT_PULLUP);
  pinMode(encoderPinSW, INPUT_PULLUP);

  // Read initial states
  lastEncoderA = digitalRead(encoderPinA);
  lastEncoderB = digitalRead(encoderPinB);

  Serial.println("Setup complete. Test your encoder:");
  Serial.println("- Turn left/right to change counter");
  Serial.println("- Push to reset counter");
  Serial.println("Using polling method (no interrupts)");

  updateDisplay();
}

void loop() {
  static unsigned long lastUpdate = 0;
  static int lastDisplayedCount = 0;

  // Check encoder state
  checkEncoder();

  // Check button state
  checkButton();

  // Update display if counter changed or every second
  if (encoderCount != lastDisplayedCount || millis() - lastUpdate > 1000) {
    updateDisplay();
    lastDisplayedCount = encoderCount;
    lastUpdate = millis();
  }

  delay(1); // Small delay to prevent overwhelming the CPU
}

void checkEncoder() {
  unsigned long currentTime = millis();

  // Debounce check
  if (currentTime - lastEncoderTime < encoderDebounce) {
    return;
  }

  int currentA = digitalRead(encoderPinA);
  int currentB = digitalRead(encoderPinB);

  // Check if A pin changed
  if (currentA != lastEncoderA) {
    lastEncoderTime = currentTime;

    // Determine direction based on A and B relationship
    if (currentA == LOW) { // A pin went LOW (falling edge)
      if (currentB == HIGH) {
        encoderCount++;
        Serial.printf("Encoder: CW, Count: %d\n", encoderCount);
      } else {
        encoderCount--;
        Serial.printf("Encoder: CCW, Count: %d\n", encoderCount);
      }
    }

    lastEncoderA = currentA;
  }

  lastEncoderB = currentB;
}

void checkButton() {
  unsigned long currentTime = millis();

  // Debounce check
  if (currentTime - lastButtonTime < buttonDebounce) {
    return;
  }

  bool currentButtonState = digitalRead(encoderPinSW);

  // Check for button press (HIGH to LOW transition)
  if (lastButtonState == HIGH && currentButtonState == LOW) {
    lastButtonTime = currentTime;
    encoderCount = 0;
    Serial.println("Button pressed - Counter reset!");
  }

  lastButtonState = currentButtonState;
}

void updateDisplay() {
  display.clearDisplay();

  // Title
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Encoder Test v2");

  // Draw separator line
  display.drawLine(0, 10, displayWidth, 10, WHITE);

  // Counter value (large text)
  display.setTextSize(3);
  display.setCursor(10, 20);
  display.println(encoderCount);

  // Instructions (small text)
  display.setTextSize(1);
  display.setCursor(0, 50);
  display.println("Turn: +/- Push: Reset");

  // Pin states for debugging
  display.setCursor(0, 58);
  display.printf("A:%d B:%d SW:%d",
                digitalRead(encoderPinA),
                digitalRead(encoderPinB),
                digitalRead(encoderPinSW));

  display.display();
}