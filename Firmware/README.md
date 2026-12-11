# LV Avionics Firmware

## Getting Started
For getting started with development, read [Getting Started](./getting-started.md).

## Platform-specific drivers

Put each driver's public header at its common root and implementations in
platform subfolders. For example:

```text
Firmware/Common/drivers/gpio/gpio.h
Firmware/Common/drivers/gpio/host/gpio.c
Firmware/Common/drivers/gpio/stm32/gpio.c
```

Include the shared interface as `#include "drivers/gpio/gpio.h"`. The host
tests automatically compile sources under `host/`; the CM4 and CM7 firmware
targets automatically compile sources under `stm32/`. Optional
platform-independent implementation files can go under `common/` and are
compiled for both. Add a new MCU backend by creating another platform folder
and selecting its name for that target in CMake.

## Platform and test macros

CMake defines `FIRMWARE_PLATFORM_HOST` or `FIRMWARE_PLATFORM_STM32` for each
target. It also defines `FIRMWARE_BUILD_DEBUG` or `FIRMWARE_BUILD_RELEASE`
according to the selected configuration. The standard `NDEBUG` macro is also
set by CMake for Release builds.

Host tests can use `#include "test/test.h"` and
`FIRMWARE_TEST_ASSERT(condition)`. It reports a failed condition and aborts
only on the host; on other platforms it does not evaluate the condition.
`firmware_test_print(text)` writes text to standard output on the host and is
a no-op on other platforms. Keep side effects out of assertion expressions.

## Credits

### 2026-2027
- Alec Kaufman
- Nathan Alger
