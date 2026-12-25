void setup() {
  pinMode(LED_BUILTIN, OUTPUT);   // the on-board LED, pin 13 on the Mega
  Serial.begin(115200);
  Serial.println("Hello from the Mega");
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  delay(500);
  digitalWrite(LED_BUILTIN, LOW);
  delay(500);
  Serial.println(millis());       // ms since power-up
}
