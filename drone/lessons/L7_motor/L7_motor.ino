const int PIN_MOTOR = 9;
const int PIN_POT = A0;
const int PIN_KILL = 2;
const int MAX_PWM = 255;

bool killed = false;

void setup() {
  pinMode(PIN_MOTOR, OUTPUT);
  analogWrite(PIN_MOTOR, 0);
  pinMode(PIN_KILL, INPUT_PULLUP);
  Serial.begin(115200);
}

void loop() {
  int pwm = map(analogRead(PIN_POT), 0, 1023, 0, MAX_PWM);

  if (digitalRead(PIN_KILL) == LOW) killed = true;   // button cuts the motor
  if (pwm < 10) killed = false;   // re-enable only at zero throttle
  if (killed) pwm = 0;

  analogWrite(PIN_MOTOR, pwm);
  Serial.print("pwm:"); Serial.println(pwm);
  delay(20);
}
