# Activity 3 – Make It Talk

🎯 **Goal:** Program the Arduino to read the sensor, turn its signal into centimetres using the datasheet, test how accurate it really is, and make it do something useful.

## Arduino code in 60 seconds

Every Arduino program (called a **sketch**) has two main parts:

```cpp
void setup() {
  // runs ONCE when the board turns on (get things ready)
}

void loop() {
  // runs OVER AND OVER, forever (do the actual work)
}
```

Three rules to remember:

- Lines that **do something** end with a semicolon `;`
- Anything after `//` is a **comment**: a note for humans that the Arduino ignores
- Spelling and capital letters **matter**: `pinMode` works, `PinMode` doesn't

## Step 1: Read the raw signal

1. Open the Arduino IDE and go to **File → New Sketch**.
2. Delete everything in the new sketch, then **copy and paste** the code below.
3. Click **Upload** (the → arrow button).
4. Open **Tools → Serial Monitor** and set the speed in the bottom-right corner to **9600 baud**.

```cpp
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
```

*Also saved as [`code/ultrasonic_raw/ultrasonic_raw.ino`](code/ultrasonic_raw/ultrasonic_raw.ino)*

**Try it:** Move your hand slowly towards the sensor and away again.

<details>
<summary>What's happening in this code?</summary>

- `pinMode(TRIG_PIN, OUTPUT)`: the Arduino will *send* signals on pin 9. Pin 9 is now defined as OUTPUT pin.
- `pinMode(ECHO_PIN, INPUT)`: the Arduino will *listen* for the Echo on pin 10 as that is now defined as the INPUT pin.
- The `digitalWrite ... HIGH ... delayMicroseconds(10) ... LOW` lines create the **10 µs trigger pulse** from the timing diagram.
- `pulseIn(ECHO_PIN, HIGH, 30000)` is a stopwatch: it measures how long the Echo pin stays HIGH.
- `Serial.print` sends text to the Serial Monitor so you can see it.

</details>

🤔 **Question:** You're seeing numbers like `1160`. *1160 what?*

> This is the key lesson: **a sensor's raw output is usually not in the units you want.** The datasheet tells you how to convert it.

## Step 2: Convert to centimetres (fill in the blanks)

Now we'll use the datasheet to turn microseconds into centimetres.

1. Create a new sketch and paste in the starter code below.
2. Replace every `___` with the correct value from your **Sensor Spec Card** (Activity 1).
3. Click **Upload**. If you get a red error message, you probably missed a blank!

```cpp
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
```

*Also saved as [`code/ultrasonic_starter/ultrasonic_starter.ino`](code/ultrasonic_starter/ultrasonic_starter.ino)*

<details>
<summary>Show answers</summary>

```cpp
const int   TRIGGER_PULSE_US = 10;    // 10 µs trigger pulse
const float US_PER_CM        = 58.0;  // µs ÷ 58 = cm
const int   MIN_RANGE_CM     = 2;     // 2 cm
const int   MAX_RANGE_CM     = 400;   // 4 m = 400 cm
const int   CYCLE_MS         = 60;    // wait at least 60 ms
```

</details>

✅ **Check:** The Serial Monitor should now show `Distance: 23.4 cm` (or similar). Hold your hand very close (under 2 cm). What happens, and why?

## Step 3: Test accuracy & resolution

**Let's test!** Use a ruler and a flat, hard object such as a book.

| Real distance (ruler) | Sensor reading | Difference |
|---|---|---|
| 5 cm | | |
| 10 cm | | |
| 20 cm | | |
| 50 cm | | |
| 1 cm (below the minimum!) | | |

Now try these at about **20 cm**:

| Test | What happened? |
|---|---|
| A **soft** object (sweater, scarf) | |
| The book held at an **angle** (tilted ~45°) | |
| A **thin** object (pen, finger) | |

🤔 **Discuss with your group:**

- **Accuracy:** How close were the readings to the ruler? Is it within what the datasheet claims?
- **Resolution:** Hold the book still. Do the decimals jump around? What's the smallest change you can reliably see?
- **Why** might soft or angled surfaces give strange readings? (*Hint: think about where the echo goes.*)

## Step 4: Make it useful: an obstacle alert

Numbers on a screen are nice, but sensors become powerful when they **trigger an action**. Let's build an **obstacle alert**, the kind of thing that could help someone with low vision.

Add these lines to your Step 2 code:

**1. At the top, under your filled-in blanks:**

```cpp
const int ALERT_DISTANCE_CM = 30;   // warn if something is closer than this
```

**2. Inside `setup()`:**

```cpp
  pinMode(LED_BUILTIN, OUTPUT);     // the small LED on the board
```

**3. Inside `loop()`, in the `else { ... }` part, right after `Serial.println(" cm");`:**

```cpp
    if (distanceCm < ALERT_DISTANCE_CM) {
      digitalWrite(LED_BUILTIN, HIGH);   // too close: LED ON
    } else {
      digitalWrite(LED_BUILTIN, LOW);    // all clear: LED OFF
    }
```

Upload and move your hand closer than 30 cm. The small **L** light on the Arduino should turn on! 🎉

**Extra challenges (if you finish early):**

- Change `ALERT_DISTANCE_CM` to suit a walking speed. How much warning would someone need?
- Show the distance in **inches** too. (*Hint: the datasheet has a second formula!*)
- Open **Tools → Serial Plotter** to see your distance as a live graph.

<details>
<summary>Show the complete solution</summary>

```cpp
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
```

*Also saved as [`code/ultrasonic_solution/ultrasonic_solution.ino`](code/ultrasonic_solution/ultrasonic_solution.ino)*

</details>

## Troubleshooting

| Problem | Try this |
|---|---|
| Red error: `'___' was not declared` | You missed a blank in Step 2 |
| Upload fails / "port not found" | Check **Tools → Port** and **Tools → Board**. Ask one of the workshop conductors for help.|
| Serial Monitor shows gibberish | Set the speed to **9600 baud** (bottom-right corner) |
| Always `0` or `Out of range` | Check the Trig and Echo wires aren't swapped (Trig → 9, Echo → 10). Make sure something is in front of the sensor. |
| Readings jump around wildly | Point the sensor at a flat, hard surface. Make sure the wires aren't loose. |
| Using PlatformIO? | Add `#include <Arduino.h>` as the first line of `src/main.cpp` |

➡️ **Next:** [Activity 4 – Is It Fit for Health?](04-reflection.md)