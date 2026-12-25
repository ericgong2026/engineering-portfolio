// Records how much the motors shake the IMU. Same wiring as tilt_rig.ino.
// Take the props off or clamp the beam so it can't move before using this.
// Serial commands (115200 baud, Serial Monitor):
//   m110     spin both motors at PWM 110 (0 stops, capped at 170)
//   g        record 700 samples at 1000 per second, stop the motors, print CSV
// Copy the CSV lines into a file such as pwm110.csv, then open it in spectrum.m.

#include <Wire.h>

const uint8_t MPU_ADDR = 0x68;
const int PIN_MOTOR_A = 9;
const int PIN_MOTOR_B = 10;
const int PIN_KILL = 2;       // button to GND
const int MAX_PWM = 170;
const unsigned long MAX_RUN_MS = 10000;  // motors stop by themselves after this
const int N = 700;
const unsigned long SAMPLE_US = 1000;

int16_t data[N][4];           // accel X, Y, Z and gyro Y, raw counts
int pwm = 0;
unsigned long startedAt = 0;

void setMotors(int v) {
  pwm = v;
  analogWrite(PIN_MOTOR_A, v);
  analogWrite(PIN_MOTOR_B, v);
  startedAt = millis();
}

void writeReg(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}

int16_t readWord() {
  uint8_t hi = Wire.read();
  uint8_t lo = Wire.read();
  return (int16_t)(((uint16_t)hi << 8) | lo);
}

bool readImu(int16_t *row) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(MPU_ADDR, (uint8_t)14) != 14) return false;
  row[0] = readWord();
  row[1] = readWord();
  row[2] = readWord();
  readWord();                 // temperature
  readWord();                 // gyro X
  row[3] = readWord();
  readWord();                 // gyro Z
  return true;
}

void record() {
  int usedPwm = pwm;
  int late = 0;
  unsigned long next = micros();
  for (int n = 0; n < N; n++) {
    while ((long)(micros() - next) < 0) {}
    if (micros() - next > SAMPLE_US / 2) late++;
    next += SAMPLE_US;
    if (digitalRead(PIN_KILL) == LOW || !readImu(data[n])) {
      setMotors(0);
      Serial.println(F("STOPPED: kill button or IMU not answering"));
      return;
    }
  }
  setMotors(0);
  Serial.print(F("# pwm ")); Serial.print(usedPwm);
  Serial.print(F(", late samples ")); Serial.println(late);
  Serial.println(F("t_s,ax_g,ay_g,az_g,gy_dps"));
  for (int n = 0; n < N; n++) {
    Serial.print(n / 1000.0, 3); Serial.print(',');
    for (int k = 0; k < 3; k++) {
      Serial.print(data[n][k] / 4096.0, 4); Serial.print(',');
    }
    Serial.println(data[n][3] / 65.5, 2);
  }
}

void setup() {
  pinMode(PIN_MOTOR_A, OUTPUT);
  pinMode(PIN_MOTOR_B, OUTPUT);
  setMotors(0);
  pinMode(PIN_KILL, INPUT_PULLUP);
  Serial.begin(115200);
  Serial.setTimeout(20);
  Wire.begin();
  Wire.setClock(400000);
  Wire.setWireTimeout(3000, true);
  writeReg(0x6B, 0x01);  // wake up, use the gyro clock
  delay(100);
  writeReg(0x1A, 0x00);  // widest filter (~260 Hz), so the shaking isn't hidden
  writeReg(0x1B, 0x08);  // gyro +-500 deg/s
  writeReg(0x1C, 0x10);  // accel +-8 g, because shaking can go past 2 g
  Serial.println(F("Ready. m110 spins the motors, g records, m0 stops"));
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'm') setMotors(constrain((int)Serial.parseInt(), 0, MAX_PWM));
    if (c == 'g') record();
  }
  if (pwm > 0 && (digitalRead(PIN_KILL) == LOW || millis() - startedAt > MAX_RUN_MS)) {
    setMotors(0);
    Serial.println(F("MOTORS OFF"));
  }
}
