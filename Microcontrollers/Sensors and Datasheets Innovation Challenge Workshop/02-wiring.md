# Activity 2 – Wire It Up

⏱️ **About 7 minutes**

🎯 **Goal:** Use the pin and voltage information from your datasheet to connect the HC-SR04 to the Arduino.

> 🔌 **Safety first: unplug the USB cable while you wire.** Only plug it back in after you've checked your wiring.

## From datasheet to wiring

Look at your **Sensor Spec Card** from Activity 1:

- The sensor needs **5 V**, so we use the Arduino's **5V** pin (not 3.3V).
- It has **4 pins**. Two are power (**VCC**, **GND**) and two are signals (**Trig**, **Echo**).
- Trig and Echo are **digital** (only HIGH or LOW), so they go to **digital pins**.

| HC-SR04 pin | Connects to Arduino | Why |
|---|---|---|
| **VCC** | **5V** | Datasheet says 5 V supply |
| **Trig** | **Digital pin 9** | Arduino *sends* the trigger pulse here |
| **Echo** | **Digital pin 10** | Arduino *listens* for the echo pulse here |
| **GND** | **GND** | Every circuit needs a ground |

> Pins 9 and 10 aren't special. Any digital pin (except 0 and 1) would work, but **your code must match your wiring**. We'll use 9 and 10 in the code.


1. Push the HC-SR04 into the breadboard so that **each of its 4 pins sits in a different row**.
2. Use a jumper wire to connect the **VCC** row to the Arduino's **5V** pin.
3. Connect the **Trig** row to **digital pin 9**.
4. Connect the **Echo** row to **digital pin 10**.
5. Connect the **GND** row to any **GND** pin on the Arduino.

> 💡 **Colour coding:** Use **red** for 5V and **black** for GND. Colour coding helps you troubleshoot when something isn't working, because you can see at a glance which wire carries power and which goes to ground, without tracing every wire.

<details>
<summary>Show answers</summary>

![hc-sr04-breadboard-wiring.png](images/hc-sr04-breadboard-wiring.png)
</details>

## ✅ Quick check

Go through this list with your group:

- [ ] VCC goes to **5V** (not 3.3V, not GND)
- [ ] GND goes to **GND**
- [ ] Trig goes to pin **9**
- [ ] Echo goes to pin **10**
- [ ] No two sensor pins share the same breadboard row
- [ ] The sensor's "eyes" face **outward**, with nothing right in front of them

✔️ All good? **Plug in the USB cable.** Nothing visible will happen yet, because the sensor waits for instructions from your code.
## If something seems wrong - Troubleshoot

| Problem | Likely cause |
|---|---|
| Sensor gets **warm** | VCC and GND are swapped. **Unplug immediately** and re-check. |
| Arduino's power light goes off when plugged in | Short circuit: 5V is touching GND somewhere |
| Not sure which pin is which | Look at the tiny labels printed on the sensor's board, next to the pins |

➡️ **Next:** [Activity 3 – Make It Talk](03-code.ipynb)