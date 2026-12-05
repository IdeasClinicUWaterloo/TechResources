// Bonus – Show the HC-SR04 distance on a 0.96" SSD1306 I2C OLED
// Needs the "Adafruit SSD1306" library (installs "Adafruit GFX" with it)

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ----- OLED (from the OLED datasheet / module listing) -----
const int SCREEN_WIDTH  = 128;    // pixels wide
const int SCREEN_HEIGHT = 64;     // pixels tall
const int OLED_ADDRESS  = 0x3C;   // I2C address (some modules use 0x3D)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ----- HC-SR04 (from Activity 3) -----
const int   TRIG_PIN         = 9;
const int   ECHO_PIN         = 10;
const int   TRIGGER_PULSE_US = 10;
const float US_PER_CM        = 58.0;
const int   MIN_RANGE_CM     = 2;
const int   MAX_RANGE_CM     = 400;
const int   CYCLE_MS         = 60;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("OLED not found - check wiring and I2C address");
    while (true);   // stop here
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.display();
}

void loop() {
  // Measure distance (same as Activity 3)
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(TRIGGER_PULSE_US);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long echoTime = pulseIn(ECHO_PIN, HIGH, 30000);
  float distanceCm = echoTime / US_PER_CM;

  // Draw on the screen
  display.clearDisplay();

  display.setTextSize(1);          // small text
  display.setCursor(0, 0);         // top-left corner (x, y)
  display.print("Distance:");

  display.setCursor(0, 24);
  if (echoTime == 0 || distanceCm < MIN_RANGE_CM || distanceCm > MAX_RANGE_CM) {
    display.setTextSize(2);
    display.print("Out of range");
  } else {
    display.setTextSize(3);        // big numbers
    display.print(distanceCm, 0);  // 0 = no decimal places
    display.setTextSize(2);
    display.print(" cm");
  }

  display.display();               // nothing appears until you call this!

  delay(CYCLE_MS);
}
