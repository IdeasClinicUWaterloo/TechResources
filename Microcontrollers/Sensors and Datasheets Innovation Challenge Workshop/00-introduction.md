# 00 – Introduction: Sensors, Signals & Your Arduino

Before we touch any hardware, here are four ideas you'll use for the rest of the workshop.

## 1. What is a sensor?

A **sensor** is a device that notices something in the physical world (light, heat, movement, distance) and turns it into an **electrical signal** that a computer can read.

Think of your own body:

| Your body | Electronics |
|---|---|
| Eyes, ears, skin (**senses**) | **Sensor** |
| Nerves carrying messages | **Wires carrying a signal** |
| Brain deciding what to do | **Microcontroller** (our Arduino) |
| Muscles reacting | **Output** (a light, a sound, a screen) |

```
 [ Real world ] → [ SENSOR ] → signal → [ ARDUINO ] → [ OUTPUT ]
   distance         HC-SR04                code         LED / screen
```

## 2. What is a signal?

A **signal** is information carried by electricity, usually as a **voltage** that changes over time.

On an Arduino Uno, signals are between **0 V** (off / nothing) and **5 V** (fully on).

## 3. Analog vs. Digital

Signals come in two flavours:

| | **Digital** | **Analog** |
|---|---|---|
| Everyday example | A light **switch**: on or off | A light **dimmer**: any level in between |
| Possible values | Only `HIGH` (5 V) or `LOW` (0 V) | Any voltage from 0 V to 5 V |
| Arduino reads it with | `digitalRead()` | `analogRead()`, which gives a number from 0 to 1023 |
| Example sensors | Button, PIR motion sensor | Light sensor, many temperature sensors |

![analog-vs-digital.png](images/analog-vs-digital.png)

> 🦇 **Our sensor is a bit sneaky.** The HC-SR04 uses **digital** pins (its signals are only ever HIGH or LOW), but the *information* is hidden in **how long** the signal stays HIGH. A longer pulse means the object is farther away. You'll find this out from the datasheet in Activity 1.

## 4. Meet the Arduino's pins

Pins are the little holes along the edges of the board. Each one has a job:

![Arduino Uno pinout](images/arduino-uno-pinout.png)

| Pin label | What it's for | Notes |
|---|---|---|
| **0 – 13** | **Digital** pins: read or send HIGH/LOW | Avoid pins 0 and 1: The Arduino uses them to talk to your computer, so plugging things in there can mess up uploads. |
| **A0 – A5** | **Analog** input pins: read voltages 0–5 V | They can also work as digital pins if you need extra |
| **5V** | Power *out* to your sensor (5 volts) | |
| **3.3V** | Power *out* to your sensor (3.3 volts) | For sensors that can't handle 5 V |
| **GND** | Ground: the "0 V" return path | **Every circuit needs it!** |

## 5. Accuracy vs. Resolution

Two words you'll see in every datasheet:

- **Resolution** is the *smallest change* the sensor can notice. A ruler marked in millimetres has better resolution than one marked only in centimetres.
- **Accuracy** is how close the sensor reading is to the *true* value.  An elastic tape measure held taut might say 10 cm when the real length is 11 cm, so it isn't accurate.

You'll test both in Activity 3.

## ✅ Quick check

1. A doorbell button is either pressed or not pressed. Is it analog or digital?
2. Which Arduino pins would you use for a sensor that outputs *any* voltage between 0 and 5 V?
3. Which pin must *every* sensor be connected to?

<details>
<summary> Show answers</summary>

1. **Digital**: it has only two states.
2. The **analog pins, A0–A5**.
3. **GND** (ground).

</details>

➡️ **Next:** [Activity 1 – Anatomy of a Datasheet](01-datasheet.md)