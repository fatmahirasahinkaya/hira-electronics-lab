\# 02 – Button \& Debounce



\*\*Goal:\*\* Read a push button with Arduino, understand floating pins, pull-down vs pull-up, and toggle an LED and buzzer.



\## Components

Arduino Uno, breadboard, push button, red LED + 220 Ω, buzzer + 100 Ω, 10 kΩ resistor, multimeter.



\## Circuit

Photos are in the images folder: exp1.jpeg (floating pin), exp2.jpeg (10 kΩ pull-down), exp3.jpeg (INPUT\_PULLUP).



\## What I measured

Voltage between pin 2 and GND (multimeter, V mode):



| State | External 10 kΩ pull-down | INPUT\_PULLUP |

|---|---|---|

| Button not pressed | 0 V | 5 V |

| Button pressed | 5 V | 0 V |



\- Floating pin (experiment 1): without a resistor, Serial Monitor showed random 0 and 1 values.

\- LED current: (5 − 2.1) / 220 ≈ 13 mA.

\- Pull-down current when pressed: 5 V / 10 kΩ = 0.5 mA.

LED current: (5 − 2.1) / 220 ≈ 13 mA.



\## What I learned

\- A floating pin reads random values, so it needs a pull resistor.

\- 10 kΩ keeps the current small (0.5 mA) when the button is pressed.

\- INPUT\_PULLUP needs no external resistor, but the logic is inverted.

