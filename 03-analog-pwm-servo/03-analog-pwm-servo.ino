// H3 - Potentiometer controls LED brightness (PWM) and servo angle
#include <Servo.h>

const int POT_PIN = A0;    // potentiometer wiper
const int LED_PIN = 5;     // LED (PWM pin). Keep it off pins 9/10: Servo library disables PWM there.
const int SERVO_PIN = 9;   // servo signal

Servo servo;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  servo.attach(SERVO_PIN);
  Serial.begin(9600);
}

void loop() {
  int reading = analogRead(POT_PIN);             // 0-1023 (10-bit ADC)
  int brightness = reading / 4;                  // 0-255  (8-bit PWM)
  int angle = map(reading, 0, 1023, 0, 180);     // 0-180 degrees

  analogWrite(LED_PIN, brightness);
  servo.write(angle);

  // Serial Plotter format: label:value,label:value
  Serial.print("reading:");
  Serial.print(reading);
  Serial.print(",angle:");
  Serial.println(angle);
  delay(50);
}
