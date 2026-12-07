#ifndef TEST_WIRE_H
#define TEST_WIRE_H
#include <Arduino.h>
#include <vector>
struct FakeWire {
  byte result[128] = {};
  std::vector<byte> probes;
  byte address = 0;
  bool begun = false;
  void begin() { begun = true; }
  void beginTransmission(byte value) { address = value; probes.push_back(value); }
  byte endTransmission() { return result[address]; }
  void reset() { for (unsigned i = 0; i < 128; ++i) result[i] = 2; probes.clear(); begun = false; }
};
extern FakeWire Wire;
#endif