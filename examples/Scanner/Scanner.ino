#include <I2CScanner.h>
I2CScanner scanner;
void setup() {
  Serial.begin(115200);
  scanner.Init(); // Initializes the default Wire bus and board pins.
}
void loop() {
  scanner.Scan();
  delay(5000);
}