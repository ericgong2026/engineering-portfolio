// Tilt rig: 1-axis attitude control on an Arduino Mega.
// Beam on a pivot, motor A on the IMU's +X end, motor B on the -X end.
// Serial commands (115200 baud, Serial Monitor):
//   a        arm (only if the beam is within 10 deg of level)
//   x        disarm
//   p4.0     set Kp      i0.5  set Ki      d0.8  set Kd
//   m80      bench-test: spin both motors at PWM 80 while disarmed (m0 stops)
// Open Tools > Serial Plotter to watch set, angle, and u.

#include <Wire.h>
#include <math.h>

const uint8_t MPU_ADDR = 0x68;
const int PIN_MOTOR_A = 9;    // motor on the IMU's +X end
const int PIN_MOTOR_B = 10;   // motor on the IMU's -X end
const int PIN_KILL = 2;       // button to GND, cuts the motors
const int PIN_POT = A0;
const bool USE_POT = false;   // true once a pot is wired to A0

const float ANGLE_SIGN = 1.0; // set to -1.0 if tipping the A end down reads negative
const unsigned long READ_US = 2000;  // read the IMU 500 times a second
// Two readings are averaged for each control step, so control runs at 250 Hz.
// Reading only once per step would make shaking near 250 Hz (15,000 rpm) look like a slow tilt.
const float ALPHA = 0.98;     // complementary filter weight on the gyro
const int BASE_PWM = 110;     // throttle both motors sit at when level
const int MAX_PWM = 170;      // cap (~2/3 power) to limit current
const float I_LIMIT = 30.0;   // integral clamp, deg*s
const float CUTOFF_DEG = 45.0;// disarm if the beam tips past this
const int MAX_BAD_READS = 3;  // disarm after this many failed IMU reads in a row

// Starting gains picked in simulation (see ../simulation), not yet tried on hardware.
// Kd must not be 0: the motors respond slowly, so P alone swings wider until it tips.
float Kp = 2.0, Ki = 0.0, Kd = 0.6;

float gyroBias = 0;
float angle = 0;
float integral = 0;
bool armed = false;
int badReads = 0;
int benchPwm = 0;
unsigned long lastRead = 0;
unsigned long lastLoop = 0;
bool haveFirst = false;       // true when the first reading of a pair is waiting
float ax1, az1, gy1;          // that first reading
int printCount = 0;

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

// Reads accel X, accel Z (in g) and gyro Y (in deg/s).
// Returns false and leaves the values alone if the IMU did not answer.
bool readImu(float &ax, float &az, float &gy) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(MPU_ADDR, (uint8_t)14) != 14) return false;
  int16_t rax = readWord();
  readWord();               // accel Y (unused)
  int16_t raz = readWord();
  readWord();               // temperature (unused)
  readWord();               // gyro X (unused)
  int16_t rgy = readWord();
  readWord();               // gyro Z (unused)
  ax = rax / 4096.0;        // +-8 g range
  az = raz / 4096.0;
  gy = rgy / 65.5;          // +-500 deg/s range
  return true;
}

void setMotors(int a, int b) {
  analogWrite(PIN_MOTOR_A, a);
  analogWrite(PIN_MOTOR_B, b);
}

void disarm() {
  armed = false;
  benchPwm = 0;
  integral = 0;
  setMotors(0, 0);
}

void printGains() {
  Serial.print(F("Kp=")); Serial.print(Kp);
  Serial.print(F(" Ki=")); Serial.print(Ki);
  Serial.print(F(" Kd=")); Serial.println(Kd);
}

void handleSerial() {
  while (Serial.available()) {
    char c = Serial.read();
    switch (c) {
      case 'a':
        if (badReads > 0) {
          Serial.println(F("IMU not answering, check its wires"));
        } else if (fabs(angle) < 10.0) {
          integral = 0;
          benchPwm = 0;
          armed = true;
          Serial.println(F("ARMED"));
        } else {
          Serial.println(F("Level the beam first"));
        }
        break;
      case 'x': disarm(); Serial.println(F("DISARMED")); break;
      case 'p': Kp = Serial.parseFloat(); printGains(); break;
      case 'i': Ki = Serial.parseFloat(); printGains(); break;
      case 'd': Kd = Serial.parseFloat(); printGains(); break;
      case 'm':
        if (!armed) benchPwm = constrain(Serial.parseInt(), 0, MAX_PWM);
        break;
      default: break;  // ignore newlines and anything else
    }
  }
}

void setup() {
  pinMode(PIN_MOTOR_A, OUTPUT);
  pinMode(PIN_MOTOR_B, OUTPUT);
  setMotors(0, 0);
  pinMode(PIN_KILL, INPUT_PULLUP);

  Serial.begin(115200);
  Serial.setTimeout(20);
  Wire.begin();
  Wire.setClock(400000);
  // Without this, a loose IMU wire can freeze the loop with the motors still on,
  // and then the kill button does nothing because it is read in the same loop.
  Wire.setWireTimeout(3000, true);

  writeReg(0x6B, 0x00);  // wake the MPU6050
  delay(100);
  writeReg(0x1A, 0x03);  // digital low-pass filter ~44 Hz (cuts motor vibration)
  writeReg(0x1B, 0x08);  // gyro +-500 deg/s
  writeReg(0x1C, 0x10);  // accel +-8 g, because motor shaking can go past 2 g

  Serial.println(F("Calibrating gyro, keep the beam still..."));
  float ax = 0, az = 1, gy = 0, sum = 0;
  int good = 0;
  for (int n = 0; n < 500; n++) {
    if (readImu(ax, az, gy)) {
      sum += gy;
      good++;
    }
    delay(2);
  }
  if (good < 500) {
    badReads = MAX_BAD_READS;
    Serial.println(F("IMU NOT FOUND or loose. Fix the wires, then press reset"));
  }
  if (good > 0) gyroBias = sum / good;
  angle = ANGLE_SIGN * atan2(-ax, az) * RAD_TO_DEG;
  Serial.print(F("Gyro bias (deg/s): ")); Serial.println(gyroBias);
  printGains();
  Serial.println(F("Send 'a' to arm, 'x' to disarm"));
  lastLoop = lastRead = micros();
}

void loop() {
  handleSerial();
  if (digitalRead(PIN_KILL) == LOW && (armed || benchPwm > 0)) {
    disarm();
    Serial.println(F("KILL BUTTON"));
  }

  unsigned long now = micros();
  if (now - lastRead < READ_US) return;
  lastRead = now;

  // 1. Read the IMU twice and average, then estimate the angle (complementary filter)
  float ax, az, gy;
  if (!readImu(ax, az, gy)) {
    if (badReads < MAX_BAD_READS) badReads++;
    if (badReads >= MAX_BAD_READS && (armed || benchPwm > 0)) {
      disarm();
      Serial.println(F("IMU LOST"));
    }
    return;                 // keep the last motor command for a single bad read
  }
  badReads = 0;
  if (!haveFirst) {
    ax1 = ax; az1 = az; gy1 = gy;
    haveFirst = true;
    return;
  }
  haveFirst = false;
  ax = (ax + ax1) / 2;
  az = (az + az1) / 2;
  gy = (gy + gy1) / 2;
  float dt = (now - lastLoop) / 1e6;
  lastLoop = now;

  float rate = ANGLE_SIGN * (gy - gyroBias);
  float accAngle = ANGLE_SIGN * atan2(-ax, az) * RAD_TO_DEG;
  angle = ALPHA * (angle + rate * dt) + (1.0 - ALPHA) * accAngle;

  float setpoint = 0;
  if (USE_POT) setpoint = analogRead(PIN_POT) / 1023.0 * 40.0 - 20.0;

  if (armed && fabs(angle) > CUTOFF_DEG) {
    disarm();
    Serial.println(F("TILT CUTOFF"));
  }

  // 2. PID and mixer
  float u = 0;
  if (armed) {
    float error = setpoint - angle;
    integral = constrain(integral + error * dt, -I_LIMIT, I_LIMIT);
    u = Kp * error + Ki * integral - Kd * rate;
    int a = constrain((int)(BASE_PWM - u), 0, MAX_PWM);
    int b = constrain((int)(BASE_PWM + u), 0, MAX_PWM);
    setMotors(a, b);
  } else {
    setMotors(benchPwm, benchPwm);
  }

  // 3. Log for the Serial Plotter at 25 Hz
  if (++printCount >= 10) {
    printCount = 0;
    Serial.print(F("set:")); Serial.print(setpoint);
    Serial.print(F(",angle:")); Serial.print(angle);
    Serial.print(F(",u:")); Serial.println(u);
  }
}
