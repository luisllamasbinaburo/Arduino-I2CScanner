#include <I2CScanner.h>
I2CScanner scanner;
byte addresses[] = {0x20, 0x21, 0x40, 0x41};
void setup() {
  Serial.begin(115200);
  scanner.Init();
}
void loop() {
  // Check() itself is silent. Print only the addresses present on the bus.
  for (size_t i = 0; i < sizeof(addresses) / sizeof(addresses[0]); ++i) {
    if (scanner.Check(addresses[i])) {
      Serial.print("Found at 0x");
      Serial.println(addresses[i], HEX);
    }
  }
  delay(5000);
}