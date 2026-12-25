const int PIN_POT = A0;

void setup() {
  Serial.begin(115200);
}

void loop() {
  int raw = analogRead(PIN_POT);              // 0..1023
  float volts = raw * 5.0 / 1023.0;           // 0..5 V
  float setDeg = raw / 1023.0 * 40.0 - 20.0;  // -20..+20, same as the tilt rig
  Serial.print("volts:");    Serial.print(volts);
  Serial.print(",set_deg:"); Serial.println(setDeg);
  delay(20);                                  // ~50 lines per second
}
