// H4 - Circuit 2: RC charging curve measured with analogRead
// Pin 7 -> 100 kOhm -> capacitor (+) ; capacitor (-) -> GND ; node between R and C -> A0
const int CHARGE_PIN = 7;
const int SENSE_PIN = A0;

const float R_OHM = 100000.0;   // resistor (ohm)
const float C_UF  = 100.0;      // capacitor (microfarad), nominal

const unsigned long TAU_MS = (unsigned long)(R_OHM * C_UF / 1000.0); // tau = R*C in ms
const unsigned long TOTAL_MS = 5UL * TAU_MS;
const unsigned long STEP_MS = TAU_MS / 20;   // 20 samples per tau

void setup() {
  Serial.begin(9600);
  pinMode(CHARGE_PIN, OUTPUT);

  // 1) discharge the capacitor through the resistor
  digitalWrite(CHARGE_PIN, LOW);
  delay(5 * TAU_MS);

  // 2) start charging and log t_ms,adc,volt
  Serial.println("t_ms,adc,volt");
  unsigned long t0 = millis();
  digitalWrite(CHARGE_PIN, HIGH);

  int lastAdc = 0;
  unsigned long next = 0;
  while (millis() - t0 <= TOTAL_MS) {
    unsigned long t = millis() - t0;
    if (t >= next) {
      lastAdc = analogRead(SENSE_PIN);
      Serial.print(t);
      Serial.print(",");
      Serial.print(lastAdc);
      Serial.print(",");
      Serial.println(lastAdc * 5.0 / 1024.0, 3);
      next += STEP_MS;
    }
  }
  Serial.println("done");
}

void loop() {}
