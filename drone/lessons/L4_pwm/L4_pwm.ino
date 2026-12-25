const int PIN_POT = A0;
const int PIN_LED = 9;   // a PWM pin

void setup() {
  pinMode(PIN_LED, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  int raw = analogRead(PIN_POT);           // 0..1023
  int duty = map(raw, 0, 1023, 0, 255);    // rescale to 0..255
  analogWrite(PIN_LED, duty);              // 0 = always off, 255 = always on
  Serial.print("duty:"); Serial.println(duty);
  delay(20);
}
