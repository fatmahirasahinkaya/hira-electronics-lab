# 04 – Transistor as a switch & RC charging

**Goal:** Drive a buzzer with a BC547 transistor instead of directly from an Arduino pin, and measure how a capacitor charges through a resistor (time constant τ = R·C).
**Components:** Arduino Uno, breadboard, BC547 (NPN), 1 kΩ resistor, active buzzer, 100 kΩ resistor, 100 µF / 16 V electrolytic capacitor, multimeter

## Circuit 1 – BC547 drives a buzzer
An Arduino pin can only give ~20 mA. The transistor lets a small base current switch a bigger buzzer current.

![circuit 1](images/devre1-bc547-buzzer.jpg)

Pin 8 → 1 kΩ → base; buzzer (+) → 5 V; buzzer (−) → collector; emitter → GND.
Before wiring I checked the BC547 in the multimeter's diode mode: ~0.6–0.7 V from base to collector and base to emitter, OL in the reverse direction.

**Base current:** (5 − 0.70) V / 1 kΩ ≈ 4.3 mA (inside the Arduino pin limit).

| Pin 8 | Buzzer | V_BE | V_CE | Transistor |
|---|---|---|---|---|
| HIGH | sounds | 0.70 V | 0.06 V | ON (saturation) |
| LOW | silent | 0 V | 4.61 V (≈ 5 V rail) | OFF |

With the transistor on, V_CE is only 0.06 V, so almost all of the supply voltage is across the buzzer. When it is off, V_CE equals the supply voltage.
Code: [exp1-bc547-buzzer.ino](exp1-bc547-buzzer/exp1-bc547-buzzer.ino)

## Circuit 2 – RC charging curve
Pin 7 → 100 kΩ → capacitor (+); capacitor (−) → GND; the node between R and C → A0.
The Arduino first discharges the capacitor, then sets pin 7 HIGH and logs the voltage on A0 every 0.5 s for 50 s.

![circuit 2](images/devre2-rc.jpg)

Expected: τ = 100 kΩ × 100 µF = **10 s**. After τ the voltage should be 63.2 % of its final value.
I fitted V(t) = V_f · (1 − e^(−t/τ)) to the data ([fit_rc.py](fit_rc.py)):

| | Value |
|---|---|
| Measured τ | **11.4 s** (±0.04) |
| Expected τ | 10 s |
| Capacitance from τ / R | ≈ **114 µF** (nominal 100 µF, electrolytics are ±20 %) |

![RC fit](images/rc_charge_fit.png)

The multimeter showed 4.91 V across the capacitor at the end, while the ADC reading (973) gave 4.75 V. The ADC reads a little low because the source resistance (100 kΩ) is much higher than the ~10 kΩ the ADC is designed for. This does not change τ, which depends on the shape of the curve, not its scale.
Data: [rc_charge.csv](data/rc_charge.csv) · Code: [exp2-rc-charge.ino](exp2-rc-charge/exp2-rc-charge.ino)

## What I learned
- A transistor is a switch: a few mA at the base control a much bigger current from collector to emitter. A saturated transistor has a very small V_CE.
- Why the base resistor: it sets the base current (I_B ≈ I_C / 10 is enough to saturate).
- A capacitor charges exponentially; τ = R·C is the time to reach 63.2 %. I found the real capacitance from my own measurement.
- Reading a high-impedance source with the ADC gives slightly low values. In biosignal circuits (ECG) an amplifier goes between the source and the ADC.

## How I used AI
Claude wrote the Arduino code and the Python fit script and helped me understand the results. I built both circuits, did all the measurements and calculations, and checked the results myself.
