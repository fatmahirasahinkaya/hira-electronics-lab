const int BTN = 2, LED = 8, BUZ = 9;
bool durum = false;
int sonOkuma = HIGH;
unsigned long sonZaman = 0;

void setup() {
  pinMode(BTN, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  pinMode(BUZ, OUTPUT);
}

void loop() {
  int okuma = digitalRead(BTN);
  if (okuma == LOW && sonOkuma == HIGH && millis() - sonZaman > 50) {
    durum = !durum;
    digitalWrite(LED, durum);
    digitalWrite(BUZ, durum);
    sonZaman = millis();
  }
  sonOkuma = okuma;
}