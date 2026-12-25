const int PIN_LED = 8;

void setup() {
  pinMode(PIN_LED, OUTPUT);
}

void loop() {
  digitalWrite(PIN_LED, HIGH);   // pin 8 at 5 V, current flows, LED on
  delay(200);
  digitalWrite(PIN_LED, LOW);    // pin 8 at 0 V, LED off
  delay(800);
}
