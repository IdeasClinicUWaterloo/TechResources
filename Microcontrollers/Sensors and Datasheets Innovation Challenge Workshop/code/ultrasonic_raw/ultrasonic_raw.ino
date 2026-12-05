// Activity 3, Step 1 – Read the raw echo time from the HC-SR04

const int TRIG_PIN = 9;    // Trig wire goes to digital pin 9
const int ECHO_PIN = 10;   // Echo wire goes to digital pin 10

void setup() {
  Serial.begin(9600);          // open a "chat window" to the computer
  pinMode(TRIG_PIN, OUTPUT);   // the Arduino SENDS on the Trig pin
  pinMode(ECHO_PIN, INPUT);    // the Arduino LISTENS on the Echo pin
}

void loop() {
  // 1. Send the "go!" pulse to the Trig pin
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // 2. Measure how long the Echo pin stays HIGH (in microseconds)
  //    If no echo comes back within 30000 µs, pulseIn gives 0
  unsigned long echoTime = pulseIn(ECHO_PIN, HIGH, 30000);

  // 3. Show the result in the Serial Monitor
  Serial.print("Echo time: ");
  Serial.print(echoTime);
  Serial.println(" microseconds");

  delay(100);   // short pause before the next reading
}
