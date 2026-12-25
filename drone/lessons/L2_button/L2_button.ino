const int PIN_BTN = 2;
const int PIN_LED = 8;
const unsigned long DEBOUNCE_MS = 30;

bool ledOn = false;
int lastReading = HIGH;
int stableState = HIGH;
unsigned long lastChange = 0;

void setup() {
  pinMode(PIN_BTN, INPUT_PULLUP);  // internal resistor holds the pin HIGH
  pinMode(PIN_LED, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  int reading = digitalRead(PIN_BTN);
  if (reading != lastReading) lastChange = millis();  // still bouncing
  lastReading = reading;

  if (millis() - lastChange > DEBOUNCE_MS && reading != stableState) {
    stableState = reading;
    if (stableState == LOW) {      // pressed (active-low)
      ledOn = !ledOn;
      digitalWrite(PIN_LED, ledOn);
      Serial.println(ledOn ? "ON" : "OFF");
    }
  }
}
