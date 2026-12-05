# Activity 4 – Is It Fit for Health?

🎯 **Goal:** Use what you learned from the datasheet *and* your own tests to decide whether a sensor is suitable for a real health application.

## Why this matters

A sensor that works on your desk might not work in someone's home. In health and aging care, a wrong reading can mean a missed fall or a false alarm at 3 a.m. **Choosing the right sensor starts with the datasheet and ends with testing in real conditions.**

## Evaluate the HC-SR04

Pick **one** scenario with your group:

| | Scenario |
|---|---|
| 🦯 **A** | An **obstacle warning** on a walking cane for someone with low vision |
| 🛏️ **B** | A **bed-exit alert** that notices when an older adult gets out of bed at night |
| 🚪 **C** | **Activity tracking**: counting how often someone walks through a doorway |

Rate the HC-SR04 for your scenario using evidence from the **datasheet** and your **tests in Activity 3**:

| Question | Evidence (datasheet or test) | 👍 / 👎 |
|---|---|---|
| Is the **range** (2 cm – 4 m) right for this? | | |
| Is the narrow **measuring angle** (15°) a help or a problem? | | |
| Was it **accurate** enough in your ruler test? | | |
| How did it handle **soft surfaces** like clothing? | | |
| Is it **small** enough? Does it need a **5 V** power supply nearby? | | |
| Does it protect **privacy**? (Think: it's not a camera.) | | |
| What would happen if it gave a **wrong reading**? | | |

**Verdict:** ✅ Suitable / ⚠️ Suitable with changes / ❌ Not suitable

**One-sentence reason:** ______________________________

## Would a different sensor be better?

Compare with the other sensors featured in this workshop:

| Sensor | Measures | Might be better for... |
|---|---|---|
| **Ultrasonic** (today) | Distance to an object | Obstacle detection, "is someone there?" |
| **PIR motion** | Movement of warm bodies (yes/no) | Room occupancy, night lighting |
| **Accelerometer** | Movement and tilt of the device itself | Fall detection, step counting (when worn) |
| **Pressure** | Force or weight | Bed or chair occupancy |
| **Light** | Brightness | Making sure rooms are lit enough |

🤔 For your scenario, which sensor would **you** pick, and what would you look for in **its** datasheet?

## Wrap-up: the process works for *every* sensor

```
 1. DATASHEET  →  2. WIRING  →  3. CODE  →  4. TEST & EVALUATE
 find power,      match pins     raw value →     does it work in
 pins, output     & voltage      real units      the real world?
```

Today you used this process on one sensor. Next time you meet a sensor you've never seen before, you know where to start: **open the datasheet.** 📖

⬅️ Back to the [README](README.md)