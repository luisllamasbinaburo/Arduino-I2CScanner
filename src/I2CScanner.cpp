#include "I2CScanner.h"

void I2CScanner::printHeader() {
  Serial.println(F("--- Scan started ---"));
}
void I2CScanner::printAdressResult(byte error, byte address) {
  if (error == 0) {
    Serial.print(F("I2C device found at address 0x"));
    if (address < 16) Serial.print("0");
    Serial.print(address, HEX);
    Serial.println(F("  !"));
    ++Devices_Count;
  } else if (error == 4) {
    Serial.print(F("Unknown error at address 0x"));
    if (address < 16) Serial.print("0");
    Serial.println(address, HEX);
  }
}
void I2CScanner::printResult() {
  if (Devices_Count == 0) Serial.println(F("No I2C devices found"));
  Serial.println(F("--- Scan finished ---\n"));
}
byte I2CScanner::scan(byte address) {
  if (address > 0x7F) return 2; // Do not truncate invalid 8-bit addresses.
  Wire.beginTransmission(address);
  return Wire.endTransmission();
}
void I2CScanner::Init() { Wire.begin(); }

bool I2CScanner::Scan() {
  printHeader();
  Devices_Count = 0;
  for (byte address = Low_Address; address < High_Address; ++address)
    printAdressResult(scan(address), address);
  printResult();
  return Devices_Count > 0;
}
bool I2CScanner::Scan(byte address) {
  printHeader();
  Devices_Count = 0;
  printAdressResult(scan(address), address);
  printResult();
  return Devices_Count > 0;
}
bool I2CScanner::Scan(byte addresses[], uint8_t length) {
  printHeader();
  Devices_Count = 0;
  if (addresses)
    for (uint8_t i = 0; i < length; ++i)
      printAdressResult(scan(addresses[i]), addresses[i]);
  printResult();
  return Devices_Count > 0;
}
bool I2CScanner::Check() {
  Devices_Count = 0;
  for (byte address = Low_Address; address < High_Address; ++address)
    if (scan(address) == 0) ++Devices_Count;
  return Devices_Count > 0;
}
bool I2CScanner::Check(byte address) {
  Devices_Count = scan(address) == 0 ? 1 : 0;
  return Devices_Count > 0;
}
bool I2CScanner::Check(byte addresses[], uint8_t length) {
  Devices_Count = 0;
  if (addresses)
    for (uint8_t i = 0; i < length; ++i)
      if (scan(addresses[i]) == 0) ++Devices_Count;
  return Devices_Count > 0;
}
void I2CScanner::Execute(I2C_Callback callback) {
  Devices_Count = 0;
  for (byte address = Low_Address; address < High_Address; ++address) {
    if (scan(address) == 0) {
      ++Devices_Count;
      if (callback) callback(address);
    }
  }
}
void I2CScanner::Execute(byte address, I2C_Callback callback) {
  Devices_Count = scan(address) == 0 ? 1 : 0;
  if (Devices_Count && callback) callback(address);
}
void I2CScanner::Execute(byte addresses[], uint8_t length, I2C_Callback callback) {
  Devices_Count = 0;
  if (addresses)
    for (uint8_t i = 0; i < length; ++i) {
      if (scan(addresses[i]) == 0) {
        ++Devices_Count;
        if (callback) callback(addresses[i]);
      }
    }
}