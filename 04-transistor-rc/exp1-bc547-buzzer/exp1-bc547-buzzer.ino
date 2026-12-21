// H4 - Circuit 1: BC547 transistor as a switch for an active buzzer
// Pin 8 -> 1 kOhm -> base. Buzzer (+) -> 5V, buzzer (-) -> collector, emitter -> GND.
const int BASE_PIN = 8;

void setup() {
  pinMode(BASE_PIN, OUTPUT);
  // For steady measurements use one of these instead of the loop below:
  //   digitalWrite(BASE_PIN, HIGH);  // transistor ON  (buzzer sounds)
  //   digitalWrite(BASE_PIN, LOW);   // transistor OFF (buzzer silent)
}

void loop() {
  digitalWrite(BASE_PIN, HIGH);   // transistor on, buzzer sounds
  delay(500);
  digitalWrite(BASE_PIN, LOW);    // transistor off, buzzer silent
  delay(500);
}
