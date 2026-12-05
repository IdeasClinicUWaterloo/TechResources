// Activity 3 – Full solution: distance + obstacle alert

const int TRIG_PIN = 9;    // Trig wire goes to digital pin 9
const int ECHO_PIN = 10;   // Echo wire goes to digital pin 10

// Values from the HC-SR04 datasheet
const int   TRIGGER_PULSE_US = 10;    // trigger pulse length (µs)
const float US_PER_CM        = 58.0;  // echo time ÷ 58 = distance in cm
const int   MIN_RANGE_CM     = 2;     // closest measurable distance
const int   MAX_RANGE_CM     = 400;   // farthest measurable distance (4 m)
const int   CYCLE_MS         = 60;    // minimum time between measurements (ms)

// Our own choice (not from the datasheet)
const int ALERT_DISTANCE_CM = 30;     // warn if something is closer than this

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);   // the small LED on the board (pin 13)
}

void loop() {
  // 1. Send the trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(TRIGGER_PULSE_US);
  digitalWrite(TRIG_PIN, LOW);

  // 2. Measure the echo time
  unsigned long echoTime = pulseIn(ECHO_PIN, HIGH, 30000);

  // 3. Convert echo time to centimetres
  float distanceCm = echoTime / US_PER_CM;

  // 4. Only trust readings inside the datasheet's range
  if (echoTime == 0 || distanceCm < MIN_RANGE_CM || distanceCm > MAX_RANGE_CM) {
    Serial.println("Out of range");
    digitalWrite(LED_BUILTIN, LOW);
  } else {
    Serial.print("Distance: ");
    Serial.print(distanceCm, 1);
    Serial.println(" cm");

    // 5. Obstacle alert: LED on if something is too close
    if (distanceCm < ALERT_DISTANCE_CM) {
      digitalWrite(LED_BUILTIN, HIGH);
    } else {
      digitalWrite(LED_BUILTIN, LOW);
    }
  }

  // 6. Wait before measuring again
  delay(CYCLE_MS);
}
