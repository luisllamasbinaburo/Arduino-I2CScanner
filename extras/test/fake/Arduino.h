#ifndef TEST_ARDUINO_H
#define TEST_ARDUINO_H
#include <cstdint>
#include <sstream>
#include <string>
typedef uint8_t byte;
#define F(x) x
#define HEX 16
struct FakeSerial {
  std::string output;
  template<class T> void print(const T& value) { std::ostringstream s; s << value; output += s.str(); }
  void print(byte value, int base) { std::ostringstream s; if (base == HEX) s << std::hex; s << static_cast<unsigned>(value); output += s.str(); }
  template<class T> void println(const T& value) { print(value); output += '\n'; }
  void println(byte value, int base) { print(value, base); output += '\n'; }
};
extern FakeSerial Serial;
#endif