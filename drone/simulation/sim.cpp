// Runs the real tilt_rig.ino against a simulated beam, motors and IMU.
// Build:  g++ -O2 -std=c++17 -Imock sim.cpp -o sim
// Use:    ./sim kp=2 ki=0 kd=0.3 csv=1
// Every option below can be set as name=value. The rig numbers are estimates,
// not measurements. Replace them with measured ones once the rig exists.
#include <cstdio>
#include <cstring>
#include <map>
#include <random>
#include <string>
#include "Arduino.h"
#include "Wire.h"
SerialMock Serial;
WireMock Wire;

std::map<std::string, double> P = {
  {"kp", 2}, {"ki", 0}, {"kd", 0},
  {"J", 4.0e-4},      // kg m^2, 25 g beam plus a 5.5 g motor and prop at each end
  {"L", 0.14},        // m, pivot to motor
  {"Tmax", 0.35},     // N, one motor at full PWM
  {"tau", 0.06},      // s, time for motor speed to respond
  {"mgh", 0.0009},    // N m, 45 g with center of mass 2 mm below the pivot
  {"coulomb", 1e-4},  // N m, pivot friction
  {"visc", 2e-5},     // N m s/rad, air drag and wires
  {"mismatch", 0.10}, // motor B this much weaker than motor A
  {"gyroNoise", 1.0}, // deg/s rms with motors running
  {"accNoise", 0.10}, // g rms with motors running
  {"bias", 1.0},      // deg/s gyro bias
  {"start", 5},       // deg, beam angle when armed
  {"tap", 0},         // deg/s given to the beam by a tap
  {"vib", 0},   // g, motor shaking on the accelerometer
  {"vf", 250}, {"rng", 8},   // Hz, and g where the accelerometer clips
  {"tapAt", 6}, {"end", 10}, {"unplug", 0}, {"csv", 0}, {"seed", 1}};

double t = 0, th = 0, om = 0, w[2] = {0, 0}, gyF = 0, axF = 0, azF = 1;
int pwm[2] = {0, 0};
bool held = true, tapped = false;
std::mt19937 rng(1);
std::normal_distribution<double> N(0, 1);

void step(double dt) {
  const double D = M_PI / 180;
  double T[2];
  for (int k = 0; k < 2; k++) {
    w[k] += (pwm[k] / 255.0 - w[k]) * dt / P["tau"];
    T[k] = P["Tmax"] * w[k] * w[k] * (k ? 1 - P["mismatch"] : 1);
  }
  if (held) { om = 0; th = P["start"] * D; }
  else {
    double q = (T[1] - T[0]) * P["L"] - P["mgh"] * sin(th) - P["visc"] * om;
    double c = P["coulomb"];
    if (fabs(om) < 1e-3 && fabs(q) < c) om = 0;
    else om += (q - c * (om > 0 ? 1 : om < 0 ? -1 : (q > 0 ? 1 : -1))) / P["J"] * dt;
    th += om * dt;
  }
  if (P["tap"] != 0 && !tapped && t >= P["tapAt"]) { om += P["tap"] * D; tapped = true; }
  double a = dt * 2 * M_PI * 44;   // IMU low-pass filter
  bool spin = pwm[0] + pwm[1] > 0;
  double s = 1 / sqrt(a / 2);      // so the noise is the stated rms after filtering
  gyF += a * (om / D + P["bias"] + (spin ? P["gyroNoise"] * s * N(rng) : 0) - gyF);
  auto clip=[&](double x){return fmax(-P["rng"],fmin(P["rng"],x));};
  double vx = spin ? P["vib"]*sin(2*M_PI*P["vf"]*t) : 0, vz = spin ? P["vib"]*cos(2*M_PI*P["vf"]*t) : 0;
  axF += a * (clip(vx-sin(th)) + (spin ? P["accNoise"] * s * N(rng) : 0) - axF);
  azF += a * (clip(vz+cos(th)) + (spin ? P["accNoise"] * s * N(rng) : 0) - azF);
  t += dt;
}
const double DT = 1e-4;
unsigned long micros() { return (unsigned long)(t * 1e6 + 0.5); }
void delay(unsigned long ms) { double e = t + ms / 1e3; while (t < e - 1e-9) step(DT); }
void pinMode(int, int) {}
int digitalRead(int) { return HIGH; }
int analogRead(int) { return 512; }
void analogWrite(int pin, int v) { pwm[pin == 10] = v; }
bool lost() { return P["unplug"] > 0 && t >= P["unplug"]; }
uint8_t WireMock::endTransmission(bool) { return lost() ? 5 : 0; }
uint8_t WireMock::requestFrom(uint8_t, uint8_t n) {
  if (lost()) { pos = 14; return 0; }
  auto put = [&](int i, double v) {
    int16_t r = (int16_t)lround(std::fmax(-32768, std::fmin(32767, v)));
    buf[i] = (uint16_t)r >> 8; buf[i + 1] = r & 255;
  };
  memset(buf, 0, 14);
  put(0, axF * 4096); put(4, azF * 4096); put(10, gyF * 65.5);
  pos = 0;
  return n;
}

#include "../tilt_rig/tilt_rig.ino"

int main(int c, char **v) {
  for (int i = 1; i < c; i++) {
    std::string s = v[i]; size_t e = s.find('=');
    if (e == std::string::npos || !P.count(s.substr(0, e))) { fprintf(stderr, "bad option %s\n", v[i]); return 1; }
    P[s.substr(0, e)] = atof(s.c_str() + e + 1);
  }
  rng.seed((int)P["seed"]);
  setup();
  char cmd[80];
  snprintf(cmd, 80, "p%.4f\ni%.4f\nd%.4f\n", P["kp"], P["ki"], P["kd"]);
  Serial.in = cmd;
  for (int i = 0; i < 100; i++) { loop(); step(DT); }
  double t0 = t; t = 0; lastLoop = lastRead = 0; (void)t0;
  Serial.in = "a"; 
  held = false;
  double outside = 0, sum2 = 0, sum = 0, peakLate = 0, peakTap = 0; int n = 0, k = 0;
  bool cut = false;
  double tap = P["tap"] != 0 ? P["tapAt"] : 0;
  if (P["csv"]) puts("t,angle,estimate,pwmA,pwmB");
  while (t < P["end"]) {
    loop(); step(DT);
    double d = th * 180 / M_PI;
    if (t > 0.01 && !armed) { cut = true; if (!P["csv"]) break; }
    if (t >= tap && fabs(d) > 3) outside = t - tap;
    if (t >= tap) peakTap = fmax(peakTap, fabs(d));
    if (t > P["end"] - 2) { sum += d; sum2 += d * d; n++; peakLate = fmax(peakLate, fabs(d)); }
    if (P["csv"] && k++ % 40 == 0) printf("%.4f,%.3f,%.3f,%d,%d\n", t, d, angle, pwm[0], pwm[1]);
  }
  if (!P["csv"]) {
    double m = n ? sum / n : 0;
    printf("cut=%d time_to_3deg=%.2f peak=%.1f late_mean=%.2f late_rms=%.2f late_peak=%.2f motors=%d,%d t=%.3f\n",
           cut, outside, peakTap, m, n ? sqrt(sum2 / n) : 0, peakLate, pwm[0], pwm[1], t);
  }
}
