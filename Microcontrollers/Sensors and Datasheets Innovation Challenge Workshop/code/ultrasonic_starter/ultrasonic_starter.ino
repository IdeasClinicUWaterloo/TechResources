// Activity 3, Step 2 – Convert echo time into distance
// Fill in every ___ using your datasheet / Sensor Spec Card.
// The code will NOT upload until all the blanks are filled in. That's on purpose!

const int TRIG_PIN = 9;    // Trig wire goes to digital pin 9
const int ECHO_PIN = 10;   // Echo wire goes to digital pin 10

// ===== FILL IN THESE BLANKS USING THE DATASHEET =====
const int   TRIGGER_PULSE_US = ___;   // How long must the trigger pulse be? (microseconds)
const float US_PER_CM        = ___;   // Echo time divided by this number = distance in cm
const int   MIN_RANGE_CM     = ___;   // Closest distance the sensor can measure (cm)
const int   MAX_RANGE_CM     = ___;   // Farthest distance the sensor can measure (cm, not metres!)
const int   CYCLE_MS         = ___;   // Minimum wait between measurements (milliseconds)
// ====================================================

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  // 1. Send the trigger pulse (length comes from the datasheet)
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(TRIGGER_PULSE_US);
  digitalWrite(TRIG_PIN, LOW);

  // 2. Measure the echo time
  unsigned long echoTime = pulseIn(ECHO_PIN, HIGH, 30000);

  // 3. Convert echo time to centimetres (formula from the datasheet)
  float distanceCm = echoTime / US_PER_CM;

  // 4. Only trust readings inside the range the datasheet promises
  if (echoTime == 0 || distanceCm < MIN_RANGE_CM || distanceCm > MAX_RANGE_CM) {
    Serial.println("Out of range");
  } else {
    Serial.print("Distance: ");
    Serial.print(distanceCm, 1);   // 1 = show one decimal place
    Serial.println(" cm");
  }

  // 5. Wait before measuring again (from the datasheet)
  delay(CYCLE_MS);
}
