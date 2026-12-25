const int PIN_TILT = 3;
const int PIN_BUZZ = 7;

void setup() {
  pinMode(PIN_TILT, INPUT_PULLUP);
  pinMode(PIN_BUZZ, OUTPUT);
}

void loop() {
  bool tipped = (digitalRead(PIN_TILT) == HIGH);  // flip to LOW if it's backwards
  digitalWrite(PIN_BUZZ, tipped);
}
