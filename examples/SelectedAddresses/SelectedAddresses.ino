#include <I2CScanner.h>
I2CScanner scanner;
byte addresses[] = {0x3C, 0x68}; // Common OLED/IMU addresses; hardware varies.
void setup() {
  Serial.begin(115200);
  scanner.Init();
}
void loop() {
  scanner.Scan(addresses, sizeof(addresses) / sizeof(addresses[0]));
  delay(5000);
}