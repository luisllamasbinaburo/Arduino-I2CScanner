# I2CScanner

Find devices on the Arduino Wire bus, check selected addresses, or call a function for each responding device.

![I2CScanner banner](docs/images/banner.svg)

[![CI](https://github.com/luisllamasbinaburo/Arduino-I2CScanner/actions/workflows/ci.yml/badge.svg)](https://github.com/luisllamasbinaburo/Arduino-I2CScanner/actions/workflows/ci.yml)
[![License: Apache-2.0](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](LICENSE)

A probe sends an address without data and checks whether a device acknowledges.
Use `Scan` for Serial output, `Check` for a silent boolean result, and `Execute`
to run your own callback. No device driver or device-specific dependency is needed.

- **Three operations:** printed scans, silent checks, and callbacks.
- **Three targets:** the configured range, one address, or a mutable address array.
- **No dynamic allocation:** the library stores only its count and range.
- **Existing API preserved:** PascalCase method names and public range fields.

## Contents

- [Quick start](#quick-start)
- [Wiring and platforms](#wiring-and-platforms)
- [Installation](#installation)
- [How it works](#how-it-works)
- [API reference](#api-reference)
- [Examples](#examples)
- [Limitations](#limitations)
- [Native tests and CI](#native-tests-and-ci)
- [License](#license)

## Quick start

Connect an I2C device to an Arduino Uno as shown below. Upload this complete sketch
and open Serial Monitor at **115200 baud**. An Uno with no device attached can also
run it and will print `No I2C devices found`.

```cpp
#include <I2CScanner.h>

I2CScanner scanner;

void setup() {
  Serial.begin(115200);
  scanner.Init();
}

void loop() {
  scanner.Scan();
  delay(5000);
}
```

This is the [Scanner example](examples/Scanner/Scanner.ino).
A responding address appears as `I2C device found at address 0x3C  !`.
The address identifies where a device responds; it does not identify its model.

## Wiring and platforms

![Default I2C wiring](docs/images/wiring.svg)

| Board / core | SDA | SCL | Logic level |
| --- | --- | --- | --- |
| Arduino Uno / AVR | A4 / SDA | A5 / SCL | 5 V |
| NodeMCU 1.0 / ESP8266 | D2 / GPIO4 | D1 / GPIO5 | 3.3 V |
| Generic classic ESP32 Dev Module | GPIO21 | GPIO22 | 3.3 V |

Connect grounds. Power the module at a voltage it supports. SDA/SCL need pull-ups
to the board's logic voltage; many modules include them. Use a suitable level
shifter when the module and controller require different bus voltages.
ESP8266 and ESP32 pins are not 5 V tolerant.

The library uses the global `Wire` bus and the board's defaults.
For an ESP8266 or ESP32 with custom pins, call `Wire.begin(sdaPin, sclPin)`
once instead of `scanner.Init()`. These pin arguments are core-specific;
the AVR Wire API does not provide them. ESP32 variants can have different defaults.
The CI matrix compiles the table's three board families; physical devices have
not been tested by the native suite.

## Installation

In Arduino IDE, search for **I2CScanner** in Library Manager, or download this
repository as a ZIP and use **Sketch > Include Library > Add .ZIP Library**.

For PlatformIO, add the Git repository to your project's existing configuration:

```ini
lib_deps =
    https://github.com/luisllamasbinaburo/Arduino-I2CScanner.git
```

Include `I2CScanner.h`. Wire is supplied by the board core.
The repository version is **1.0.2**; publishing a release tag is a separate step.

## How it works

The default range is **[1, 127)**: addresses 0x01 through 0x7E.
`High_Address` is exclusive, matching earlier versions. For the usual
non-reserved 7-bit range, set `Low_Address = 0x08` and `High_Address = 0x78`.

Each candidate calls `Wire.beginTransmission(address)`, then
`Wire.endTransmission()`. A zero status counts as a response.
`Scan` prints unknown errors (Wire status 4); the other methods stay silent.
Every public scan/check/execute call resets `Devices_Count` and records the
number of successful probes in that call, including calls with a null callback.

An empty/reversed range, an empty array, or a null array performs no probes.
Addresses above 0x7F are rejected without sending them to Wire. An array with a
duplicate address probes it twice and counts both acknowledgements.

## API reference

| Member | Meaning |
| --- | --- |
| `I2CScanner scanner;` | Create a scanner; count starts at zero |
| `void Init()` | Initialize global Wire with default board settings |
| `uint8_t Low_Address` | Inclusive start, default 1 |
| `uint8_t High_Address` | Exclusive end, default 127 |
| `uint8_t Devices_Count` | Successful probes from the most recent operation |

| Printed result | Silent result | Callback |
| --- | --- | --- |
| `bool Scan()` | `bool Check()` | `void Execute(I2C_Callback callback)` |
| `bool Scan(byte address)` | `bool Check(byte address)` | `void Execute(byte address, I2C_Callback callback)` |
| `bool Scan(byte addresses[], uint8_t length)` | `bool Check(byte addresses[], uint8_t length)` | `void Execute(byte addresses[], uint8_t length, I2C_Callback callback)` |

`I2C_Callback` is `void (*)(byte)`. The callback receives the responding address.
`Scan` and `Check` return true if at least one probe succeeds.
Arrays retain their original mutable-pointer API; their contents are not changed.
The 8-bit length supports up to 255 entries.

## Examples

| Sketch | Purpose | Hardware |
| --- | --- | --- |
| [Scanner](examples/Scanner/Scanner.ino) | Print all responding addresses | Any supported board; I2C device optional |
| [Check](examples/Check/Check.ino) | Store/use individual silent check results | Optional devices at selected addresses |
| [Execute](examples/Execute/Execute.ino) | Receive addresses in a callback | Optional I2C devices |
| [SelectedAddresses](examples/SelectedAddresses/SelectedAddresses.ino) | Probe only 0x3C and 0x68 | Optional OLED / IMU; addresses vary |

## Limitations

- Probes are synchronous. A stuck bus may block until the board core's timeout;
  this library adds no bus recovery or timeout control.
- An ACK establishes presence, not device identity or full functionality.
  Some devices do not tolerate generic probing; consult their data sheets.
- Use 7-bit addresses, not shifted 8-bit read/write address bytes.
- The library supports only global `Wire`; it does not select secondary buses.
- Callbacks execute synchronously. Keep them brief and avoid recursively using
  the same scanner, which would overwrite its operation count.

## Native tests and CI

The native test compiles the production `I2CScanner.cpp` against small Wire and
Serial fakes. It checks ACK/NACK, status 4 output, range endpoints, all overloads,
counts, callbacks, invalid addresses and null/empty lists. It cannot verify
electrical wiring or hardware driver behavior.

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

GitHub Actions runs native tests with address/undefined-behavior sanitizers and
compiles every example for Uno, NodeMCU and generic ESP32.
SVG source files are in [docs/images](docs/images).

## License

[Apache License 2.0](LICENSE). Created by [Luis Llamas](https://www.luisllamas.es).
See the [original article](https://www.luisllamas.es/libreria-arduino-i2cscanner/).
