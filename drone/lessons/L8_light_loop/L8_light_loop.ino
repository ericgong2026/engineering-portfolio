// Closed-loop light control: LED (actuator) -> photoresistor (sensor).
// Serial Monitor at 115200: send p0.5 to set Kp, i2 to set Ki.
const int PIN_LED = 9;
const int PIN_LDR = A1;
const int PIN_POT = A0;
const unsigned long LOOP_MS = 10;   // 100 Hz

float Kp = 0.3, Ki = 0.0;
float integral = 0;
float meas = 0;
unsigned long lastLoop = 0;
int printCount = 0;

void handleSerial() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 'p') Kp = Serial.parseFloat();
    else if (c == 'i') { Ki = Serial.parseFloat(); integral = 0; }
    else continue;                    // ignore newlines etc.
    Serial.print("Kp="); Serial.print(Kp);
    Serial.print(" Ki="); Serial.println(Ki);
  }
}

void setup() {
  pinMode(PIN_LED, OUTPUT);
  Serial.begin(115200);
  Serial.setTimeout(20);
  meas = analogRead(PIN_LDR);
  lastLoop = millis();
}

void loop() {
  handleSerial();
  unsigned long now = millis();
  if (now - lastLoop < LOOP_MS) return;
  float dt = (now - lastLoop) / 1000.0;
  lastLoop = now;

  float setpoint = analogRead(PIN_POT);            // 0..1023
  meas += 0.3 * (analogRead(PIN_LDR) - meas);      // light low-pass
  float error = setpoint - meas;

  float u = Kp * error + Ki * integral;
  if (u > 255) u = 255;
  else if (u < 0) u = 0;
  else integral += error * dt;   // anti-windup: only integrate when not maxed out
  analogWrite(PIN_LED, (int)u);

  if (++printCount >= 4) {       // plot at 25 Hz
    printCount = 0;
    Serial.print("set:");    Serial.print(setpoint);
    Serial.print(",meas:");  Serial.print(meas);
    Serial.print(",u:");     Serial.println(u);
  }
}
