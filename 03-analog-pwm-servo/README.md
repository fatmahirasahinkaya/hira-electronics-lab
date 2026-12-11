# 03 – Analog input, PWM & servo

**Goal:** Read an analog voltage with the Arduino ADC, understand voltage dividers, and use one potentiometer to control an LED (PWM) and a servo at the same time.
**Components:** Arduino Uno, breadboard, 10 kΩ potentiometer, red LED + 220 Ω, SG90 servo, 10 kΩ / 1 kΩ resistors, multimeter
**Circuit (final, pot + LED + servo):** ![circuit](images/exp3-servo.jpg)

## Experiment 1 – Voltage divider
Vout = Vin × R2 / (R1 + R2). I measured Vin and Vout with the multimeter and compared with the calculation.

| Divider | Vin (V) | Vout calculated (V) | Vout measured (V) |
|---|---|---|---|
| 10 kΩ + 10 kΩ | 5.03 | 2.515 | 2.50 |
| 10 kΩ + 1 kΩ | 5.02 | 0.456 | 0.45 |

Both are within ~1.5 % of the calculation (resistor tolerance). ADC readings were not recorded.
![10k + 10k](images/exp1-divider-10k-10k.jpg) ![10k + 1k](images/exp1-divider-10k-1k.jpg)

Data: [voltage_divider.csv](data/voltage_divider.csv)

## Experiment 2 – Potentiometer → LED brightness (PWM)
A potentiometer is an adjustable voltage divider. `analogRead` gives 0–1023, `analogWrite` takes 0–255, so the reading is divided by 4.
I set fixed PWM values and measured the average voltage on the LED pin:

| analogWrite | Duty (value/255) | Expected (V) | Measured (V) |
|---|---|---|---|
| 0 | 0 % | 0 | 0 |
| 64 | 25 % | 1.17 | 1.19 |
| 127 | 50 % | 2.33 | 2.34 |
| 255 | 100 % | 4.68 | 4.68 |

The multimeter shows the *average* of the fast on/off signal, and it is proportional to the duty cycle.
At full duty the pin gives 4.68 V, not 5.03 V: the pin drops a little voltage while it supplies ~13 mA to the LED.
![pot and LED](images/exp2-pot-led.jpg)

Serial Plotter: ![serial plotter](images/serial-plotter.png)

Video: [exp2-pot-led.mp4](videos/exp2-pot-led.mp4)



https://github.com/user-attachments/assets/50cc9e4f-7d34-42b3-9b3a-f9f3614ebda1



Data: [pwm.csv](data/pwm.csv)

## Experiment 3 – Potentiometer → servo angle
The servo gets a pulse every 20 ms; the pulse length sets the angle (about 0.5 ms → 0°, 2.4 ms → 180°).
I measured the average voltage on the signal pin and estimated the pulse length (average V = pulse / 20 ms × 5 V):

| Angle | Pot reading | Expected avg (V) | Measured avg (V) | Pulse from measurement (ms) |
|---|---|---|---|---|
| 0° | 0 | 0.14 | 0.10 | 0.40 |
| 90° | 510 | 0.37 | 0.36 | 1.43 |
| 180° | 1023 | 0.60 | 0.57 | 2.27 |

So I could check the servo signal with a multimeter, without an oscilloscope.
Video: [exp3-servo.mp4](videos/exp3-servo.mp4)



https://github.com/user-attachments/assets/f04749c6-9c05-42cd-bda0-07ee35567bc2



Data: [servo.csv](data/servo.csv)

## What I learned
- The ADC turns 0–5 V into 0–1023 (10 bit); PWM output has 256 steps (8 bit).
- PWM gives an "analog-like" average voltage by switching a pin on and off very fast.
- A servo reads its angle from the pulse length, not from the average voltage.
- LED brightness looks non-linear to the eye.

## Code
[03-analog-pwm-servo.ino](03-analog-pwm-servo.ino) – written by Claude (I do not write code yet; I built the circuits and did all measurements).
