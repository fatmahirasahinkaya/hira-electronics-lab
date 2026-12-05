const int BTN = 2;

void setup() {
  pinMode(BTN, INPUT);   // dış 10k pull-down kullanıyoruz
  Serial.begin(9600);
}

void loop() {
  Serial.println(digitalRead(BTN));
  delay(100);
}