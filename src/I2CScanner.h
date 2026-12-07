/* Copyright (c) 2018 Luis Llamas. Licensed under Apache-2.0. */
#ifndef I2C_SCANNER_H
#define I2C_SCANNER_H
#include <Arduino.h>
#include <Wire.h>

typedef void (*I2C_Callback)(byte);

class I2CScanner {
protected:
  void printHeader();
  void printAdressResult(byte error, byte address);
  void printResult();
  byte scan(byte address);
public:
  uint8_t Devices_Count = 0;
  uint8_t Low_Address = 1;
  uint8_t High_Address = 127; // Exclusive upper bound.

  void Init();
  bool Scan();
  bool Scan(byte address);
  bool Scan(byte addresses[], uint8_t length);
  bool Check();
  bool Check(byte address);
  bool Check(byte addresses[], uint8_t length);
  void Execute(I2C_Callback callback);
  void Execute(byte address, I2C_Callback callback);
  void Execute(byte addresses[], uint8_t length, I2C_Callback callback);
};
#endif