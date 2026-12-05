# Activity 1 – Anatomy of a Datasheet

🎯 **Goal:** Find everything you need to wire and code the HC-SR04 by reading its datasheet.

## What is a datasheet?

A **datasheet** is a document written by the company that makes a part. It's the official instruction manual. Whenever you're unsure about a sensor, the answer is almost always in the datasheet.

Datasheets can look scary (lots of numbers, graphs and jargon), but here's the secret:

> 🔑 **You never read a datasheet cover to cover.** You go in looking for *specific answers*, just like using a dictionary.

The questions you'll almost always ask are:

1. **What power does it need?** (voltage and current)
2. **What are its pins and how to connect them?**
3. **How does it work?**
4. **What does its output look like, and in what units?**
5. **How do I turn that output into something useful?**

## The anatomy of a datasheet

Most datasheets have sections like these, though names and order vary between manufacturers:

| Section | Answers the question... | Sometimes called |
|---|---|---|
| **Overview / Features** | What is this thing and what is it good for? | Description, Product features |
| **Electrical Parameters** | What power does it need? How far/fast/precise is it? | Specifications, Electrical characteristics, Absolute maximum ratings |
| **Pin Description** | Which pin does what? | Pinout, Pin configuration, Wiring |
| **Timing Diagram** | What do the signals look like over time? | Waveforms, Operation |
| **Application Notes** | How do I actually use it? Any formulas? | Usage, Typical application |
| **Dimensions** | How big is it physically? | Mechanical drawing |

> ⚠️ **"Absolute maximum ratings"** are the limits that will **damage** the part. They are *not* the values you should run it at!

## 🔍 Scavenger Hunt

Open the HC-SR04 datasheet: [`datasheets/HC-SR04.pdf`](datasheets/HCSR04.pdf)

Work in your group to find these answers. Write them down; **you'll need them in Activities 2 and 3!**

| # | Question | Your answer |
|---|---|---|
| 1 | What **supply voltage** does the sensor need? | |
| 2 | How much **current** does it use while working? | |
| 3 | How many **pins** does it have, and what are they called? | |
| 4 | What is the **minimum** distance it can measure? | |
| 5 | What is the **maximum** distance it can measure? | |
| 6 | What is its **measuring angle**? | |
| 7 | To start a measurement, you send a pulse to the **Trig** pin. How **long** must that pulse be? | |
| 8 | What does the **Echo** pin send back? | |
| 9 | What **formula** turns the echo time into **centimetres**? | |
| 10 | How long should you **wait between measurements**? | |
| 11 | What **resolution / accuracy** does it claim? | |

💡 **Hints:** Questions 1–6 are in the *Electrical Parameters* table. Questions 7–10 are near the *Timing Diagram*. Question 11 may be in the *Features* list.

<details>
<summary>Show answers</summary>

Values can differ slightly between manufacturers, so **trust your own datasheet** if it says something different.

| # | Answer |
|---|---|
| 1 | **5 V DC** |
| 2 | **15 mA** |
| 3 | **4 pins: VCC, Trig, Echo, GND** |
| 4 | **2 cm** |
| 5 | **4 m (400 cm)** |
| 6 | **15°** |
| 7 | **10 µs** (microseconds, or millionths of a second) |
| 8 | A **HIGH pulse** whose **length (time)** is proportional to the distance |
| 9 | **distance in cm = echo time in µs ÷ 58** |
| 10 | **At least 60 ms** (milliseconds, or thousandths of a second) |
| 11 | About **3 mm** |

</details>

## Reading the timing diagram

The timing diagram is a picture of the signals over time. Read it from left to right:

![hc-sr04-timing-diagram.png](images/hc-sr04-timing-diagram.png)


1. **Trigger:** The Arduino sends a short **10 µs HIGH pulse** to the **Trig** pin. That's the "go!" signal.
2. **Sound burst:** The sensor sends out **8 pulses of ultrasound** at 40 kHz. You can't hear them, and you don't have to do anything here.
3. **Echo:** The sensor sets the **Echo** pin **HIGH** and keeps it HIGH until the sound bounces back.
4. **Your job:** Measure how long Echo stayed HIGH. **Longer pulse = farther object.**

## 🤔 Where does "÷ 58" come from?

The datasheet gives you the number, but here's why it works:

- Sound travels at about **343 metres per second**, which is about **0.0343 cm per microsecond**.
- The sound has to go **there and back**, so it travels **twice** the distance.
- So, **1 cm away** takes: (2 × 1 cm) ÷ 0.0343 cm/µs ≈ **58 µs**

That means every **58 µs** of echo time equals **1 cm** of distance. This is exactly what the datasheet means when it says the output is *proportional* to distance.

## Fill in your Sensor Spec Card

Summarise everything on one card so you don't have to dig through the datasheet every time.

| **HC-SR04 Sensor Spec Card** | |
|---|---|
| Measures | |
| Signal type (analog / digital) | |
| Supply voltage | |
| Pins | |
| Range of distance | |
| Measuring angle | |
| Trigger pulse | |
| Output | |
| Formula to cm | |
| Time between readings | |
| Resolution | |

## 🤔 What if you were using a 3.3 V board?

Datasheets don't just help you with the **sensor**. Your **microcontroller** has a datasheet too, and you need *both* to connect things safely.

Every microcontroller is designed to work at a certain **voltage**, which is the highest voltage its pins can safely handle:

| Board | Pin voltage |
|---|---|
| **Arduino Uno R4 Minima** (what we're using) | **5 V** |
| ESP32 | 3.3 V |
| Raspberry Pi Pico | 3.3 V |

You can find this in the board's own datasheet or tech specs, usually listed as **"Operating voltage"** or **"I/O voltage"**.

Now look back at the HC-SR04 datasheet. The **Echo** pin sends back a **5 V** signal.

- ✅ **On our Arduino Uno R4 Minima:** the board works at 5 V, and the Echo signal is 5 V. **They match, so it's safe!**
- ⚠️ **On a 3.3 V board (like an ESP32):** a 5 V signal is *more* than the pin can handle, and it could damage the board over time. You'd need to lower the signal first, for example with two resistors set up as a **voltage divider**.

> 🔑 **The lesson:** Before connecting anything, check **two** datasheets: one for what the sensor *sends out*, and one for what the microcontroller can *take in*. If they don't match, you need to fix that before you plug in.

➡️ **Next:** [Activity 2 – Wire It Up](02-wiring.md)
