const int PIN_LED_A = 8;
const int PIN_LED_B = 9;
const int PIN_POT = A0;
const unsigned long LOOP_US = 4000;   // 250 Hz, same as the tilt rig

unsigned long lastLoop = 0, lastA = 0, lastB = 0;
unsigned long worstUs = 0;
bool a = false, b = false;
int count = 0;

void setup() {
  pinMode(PIN_LED_A, OUTPUT);
  pinMode(PIN_LED_B, OUTPUT);
  Serial.begin(115200);
  lastLoop = micros();
}

void loop() {
  // Two blinkers at different rates, no delay() anywhere
  unsigned long nowMs = millis();
  if (nowMs - lastA >= 500) { lastA = nowMs; a = !a; digitalWrite(PIN_LED_A, a); }
  if (nowMs - lastB >= 130) { lastB = nowMs; b = !b; digitalWrite(PIN_LED_B, b); }

  // Fixed-rate "control" loop
  unsigned long now = micros();
  if (now - lastLoop < LOOP_US) return;
  unsigned long dtUs = now - lastLoop;
  lastLoop = now;
  if (dtUs > worstUs) worstUs = dtUs;

  int raw = analogRead(PIN_POT);
  if (++count >= 50) {                // print 5 times a second
    count = 0;
    Serial.print("pot:");            Serial.print(raw);
    Serial.print(",worst_dt_us:");   Serial.println(worstUs);
    worstUs = 0;
  }
}
