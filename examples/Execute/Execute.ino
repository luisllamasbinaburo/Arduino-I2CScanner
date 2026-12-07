#include <I2CScanner.h>
I2CScanner scanner;
void onDevice(byte address) {
  Serial.print("Found at 0x");
  Serial.println(address, HEX);
}
void setup() {
  Serial.begin(115200);
  scanner.Init();
}
void loop() {
  // Run once for each address that acknowledges the probe.
  scanner.Execute(onDevice);
  delay(5000);
}