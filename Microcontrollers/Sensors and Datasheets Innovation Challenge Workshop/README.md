# Sensors & Datasheets: A Beginner's Workshop

Welcome! In this workshop you'll learn how to take a sensor you've never seen before, read its datasheet, wire it up, and write code that turns its signal into something useful. No coding or electronics experience needed.

Our hands-on sensor is the **HC-SR04 ultrasonic distance sensor**. It works like a bat: it sends out a sound too high for us to hear and times how long the echo takes to come back.

## Duration

**40 mins**

## Learning Outcomes

Participants will:

- Interpret sensor datasheets
- Distinguish analog and digital sensors
- Understand sensor accuracy and resolution
- Evaluate sensor suitability for health applications

## Resources Required
- Ultrasonic distance sensor (HC-SR04), one per group
- Microcontroller (Arduino Uno R4 Minima) + USB cables
- Breadboards
- Male-to-male and female-to-female jumper wires
- One laptop per group with the [Arduino IDE](https://www.arduino.cc/en/software) installed (or PlatformIO in VS Code)
- A ruler or measuring tape per group
- Something soft (a sweater or scarf) and something hard (a book or box) for testing

## Workshop Schedule

| Time | Section | What you'll do |
|---|---|---|
| 0–5 min | [00 – Introduction](00-introduction.ipynb) | Sensors, signals, analog vs. digital, Arduino pins |
| 5–13 min | [Activity 1 – Anatomy of a Datasheet](01-datasheet.ipynb) | Datasheet scavenger hunt + fill in a sensor spec card |
| 13–20 min | [Activity 2 – Wire It Up](02-wiring.ipynb) | Connect the sensor using what the datasheet told you |
| 20–35 min | [Activity 3 – Make It Talk](03-code.ipynb) | Read the sensor, convert to cm, test accuracy, build an obstacle alert |
| 35–40 min | [Activity 4 – Is It Fit for Health?](04-reflection.ipynb) | Evaluate the sensor for real-world health applications |

## How to Use This Repo

- Grey boxes are code. Copy them into the Arduino IDE (there's a copy button in the top-right corner of each box).
- Click **▶ Show answer** sections only *after* you've tried!
- Finished sketches are in the [`code/`](code/) folder in case you get stuck.

```
├── README.md                  ← you are here
├── 00-introduction.ipynb
├── 01-datasheet.ipynb
├── 02-wiring.ipynb
├── 03-code.ipynb
├── 04-reflection.ipynb
├── bonus-oled.ipynb
├── datasheets/                ← sensor datasheets (PDF)
├── images/                    ← diagrams and photos
└── code/
    ├── ultrasonic_raw/        ← Activity 3, Step 1
    ├── ultrasonic_starter/    ← Activity 3, Step 2 (fill in the blanks)
    ├── ultrasonic_solution/   ← Activity 3, full solution
    └── oled_solution/         ← Bonus solution
```
## Age-Related Sensory Applications

**Vision**
- Ambient light sensing
- Obstacle detection ← *today's sensor (HC-SR04)*

**Hearing**
- Sound level monitoring
- Hearing assistance triggers

**Sensory-Cognition**
- Movement monitoring
- Activity tracking

**Sensory Comfort**
- Temperature and humidity monitoring

## Featured Sensors

**Environmental**
- Temperature
- Humidity
- Light

**Human Activity**
- Accelerometers
- Distance sensors ← *today's sensor (HC-SR04)*
- Motion sensors

**Health**
- Heart rate sensors
- Pressure sensors