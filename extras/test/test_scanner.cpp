#include <I2CScanner.h>
#include <cstdlib>
#include <iostream>
#include <vector>
FakeSerial Serial;
FakeWire Wire;
std::vector<byte> callbacks;
void found(byte address) { callbacks.push_back(address); }
#define CHECK(x) do { if (!(x)) { std::cerr << "Failed line " << __LINE__ << ": " #x "\n"; std::exit(1); } } while (0)
int main() {
  Wire.reset();
  I2CScanner scanner;
  CHECK(scanner.Devices_Count == 0);
  scanner.Init();
  CHECK(Wire.begun);
  Wire.result[0x3c] = 0;
  Wire.result[0x68] = 0;
  CHECK(scanner.Check());
  CHECK(scanner.Devices_Count == 2);
  CHECK(Wire.probes.size() == 126);
  CHECK(Wire.probes.front() == 1 && Wire.probes.back() == 126);
  CHECK(Serial.output.empty());
  CHECK(scanner.Check(0x3c) && scanner.Devices_Count == 1);
  CHECK(!scanner.Check(0x20) && scanner.Devices_Count == 0);
  byte addresses[] = {0x3c, 0x20, 0x68};
  CHECK(scanner.Check(addresses, 3) && scanner.Devices_Count == 2);
  CHECK(!scanner.Check(nullptr, 3) && scanner.Devices_Count == 0);
  CHECK(!scanner.Check(addresses, 0));
  const size_t probes = Wire.probes.size();
  CHECK(!scanner.Check(0x80));
  CHECK(Wire.probes.size() == probes);
  scanner.Execute(addresses, 3, found);
  CHECK(callbacks.size() == 2 && callbacks[0] == 0x3c && callbacks[1] == 0x68);
  CHECK(scanner.Devices_Count == 2);
  callbacks.clear();
  scanner.Execute(0x3c, found);
  CHECK(callbacks.size() == 1 && scanner.Devices_Count == 1);
  scanner.Execute(0x68, nullptr);
  CHECK(scanner.Devices_Count == 1);
  scanner.Execute(nullptr, 3, found);
  CHECK(scanner.Devices_Count == 0);
  callbacks.clear();
  scanner.Low_Address = 0x3c;
  scanner.High_Address = 0x3d;
  scanner.Execute(found);
  CHECK(callbacks.size() == 1 && scanner.Devices_Count == 1);
  scanner.High_Address = scanner.Low_Address;
  CHECK(!scanner.Check());
  scanner.Low_Address = 1;
  scanner.High_Address = 127;
  Wire.result[0x20] = 4;
  CHECK(scanner.Scan());
  CHECK(scanner.Devices_Count == 2);
  CHECK(Serial.output.find("Unknown error at address 0x20") != std::string::npos);
  CHECK(Serial.output.find("Scan finished") != std::string::npos);
  CHECK(scanner.Scan(addresses, 3) && scanner.Devices_Count == 2);
  CHECK(scanner.Scan(0x3c) && scanner.Devices_Count == 1);
  CHECK(!scanner.Scan(nullptr, 2));
  Wire.reset();
  CHECK(!scanner.Scan());
  CHECK(Serial.output.find("No I2C devices found") != std::string::npos);
  std::cout << "I2CScanner regression checks passed\n";
}