// Just enough of the Arduino API to run tilt_rig.ino on a computer.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <string>
#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define INPUT_PULLUP 2
#define RAD_TO_DEG 57.29577951308232
#define F(x) x
const int A0 = 54;
template <class T, class L, class H> T constrain(T x, L lo, H hi) {
  return x < lo ? (T)lo : (x > hi ? (T)hi : x);
}
unsigned long micros();
void delay(unsigned long ms);
void pinMode(int, int);
int digitalRead(int pin);
int analogRead(int pin);
void analogWrite(int pin, int value);
struct SerialMock {
  std::string in, out;
  void begin(long) {}
  void setTimeout(int) {}
  int available() { return (int)in.size(); }
  int read() { int c = in[0]; in.erase(0, 1); return c; }
  float parseFloat() {
    size_t n = 0;
    float v = 0;
    try { v = std::stof(in, &n); } catch (...) { n = 0; }
    in.erase(0, n);
    return v;
  }
  long parseInt() { return (long)parseFloat(); }
  void print(const char *s) { out += s; }
  void print(double v) { out += std::to_string(v); }
  void println(const char *s) { print(s); out += "\n"; }
  void println(double v) { print(v); out += "\n"; }
};
extern SerialMock Serial;
