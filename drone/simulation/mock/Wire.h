// Pretend MPU6050: hands the sketch raw counts made from the simulated beam.
#pragma once
#include <cstdint>
struct WireMock {
  uint8_t buf[14]; int pos = 0;
  void begin() {}
  void setClock(long) {}
  void setWireTimeout(long, bool) {}
  void beginTransmission(uint8_t) {}
  void write(uint8_t) {}
  uint8_t endTransmission(bool stop = true);
  uint8_t requestFrom(uint8_t, uint8_t n);
  int read() { return pos < 14 ? buf[pos++] : -1; }
};
extern WireMock Wire;
