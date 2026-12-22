# Copilot Instructions for HPR Avionics Firmware

## Repository Overview

This repository contains embedded firmware for the High Powered Rocket (HPR) project, focusing on STM32 microcontroller development. The active development work is in the `Firmware` directory, while `Legacy` contains older code and `IREC_2027` holds competition-related materials.

## Build System & Commands

### CMake/Ninja-Based Build

The project uses CMake with Ninja generator. Common commands from the repository root:

**Configure a target:**
```bash
cmake -S Firmware/LVA_FlightControlModule/<Target> -B Firmware/LVA_FlightControlModule/<Target>/build \
  -G Ninja -DCMAKE_C_COMPILER=clang
cmake --build Firmware/LVA_FlightControlModule/<Target>/build
```

**Use CMake presets (preferred):**
```bash
cd Firmware/LVA_FlightControlModule/CM4
cmake --preset Debug    # or Release
cmake --build --preset Debug
```

### Platform-Specific Build Scripts

The `LVA_FlightControlModule` directory contains build scripts for each target:

| Target | Unix Script | Windows Batch |
|--------|-------------|---------------|
| CM4/CM7 (both) | `build-release-all.sh` / `build-debug-all.sh` | `build-release-all.bat` / `build-debug-all.bat` |
| CM4 only | `build-cm4-*.sh` | `build-cm4-*.bat` |
| CM7 only | `build-cm7-*.sh` | `build-cm7-*.bat` |

### Host Testing

Run host-side smoke tests (portable C/C++ code):
```bash
cmake -S Firmware/LVA_FlightControlModule/Host \
  -B Firmware/LVA_FlightControlModule/Host/build \
  -G Ninja -DCMAKE_C_COMPILER=clang
ctest --test-dir Firmware/LVA_FlightControlModule/Host/build --output-on-failure
```

## Architecture & Project Structure

### Multi-Core Flight Controller (LVA)

The `LVA_FlightControlModule` implements a dual-core STM32H755 flight controller:
- **CM4** (Core-M4): Handles low-level peripherals, sensors, actuators
- **CM7** (Core-M7): Handles high-level control logic, navigation
- **Host**: Cross-platform test harness for portable firmware portions

### Directory Organization per Core

```text
Firmware/LVA_FlightControlModule/
├── CM4/              # Core-M4 specific source & CMake config
├── CM7/              # Core-M7 specific source & CMake config
├── Host/             # Portable test harness (cross-compiler friendly)
├── Common/           # Shared headers/include paths for both cores
├── Drivers/          # Platform-agnostic driver interfaces
│   └── <device>/     # e.g., gpio/, imu/, adc/
│       ├── gpio.h            # Public interface
│       ├── host/gpio.c       # Host test implementation
│       ├── stm32/gpio.c      # MCU HAL implementation
│       └── common/*.c        # Optional shared logic
├── Firmware/         # Core firmware entry points & main logic
└── CMakeLists.txt    # Root build config (adds each subdir as include path)
```

### Platform Macros (defined by CMake)

| Macro | Value when... |
|-------|---------------|
| `FIRMWARE_PLATFORM_HOST` | Building host test harness |
| `FIRMWARE_PLATFORM_STM32` | Building for STM32 (either CM4 or CM7) |
| `FIRMWARE_BUILD_DEBUG` | Debug configuration selected |
| `FIRMWARE_BUILD_RELEASE` | Release configuration selected |
| `NDEBUG` | Release build (standard CMake behavior) |

### Test Framework Macros

Host tests can use these (no-op on MCU targets):
```c
#include "test/test.h"

// Macro: reports failure, aborts only on host
FIRMWARE_TEST_ASSERT(condition);

// Macro: platform-independent output
firmware_test_print(text);
```

## Coding Conventions

### Driver Pattern

1. **Define interface first** in `Drivers/<device>/<device>.h`
2. **Implement per-platform**:
   - `host/` for host tests (uses standard C)
   - `stm32/` for STM32 HAL implementation
   - `common/` for logic applicable to all platforms
3. **Include path**: Add platform subfolders via CMake; use `#include "drivers/gpio/gpio.h"`

### Core Entry Points

Each core has its own startup sequence:
- `main()` performs platform-specific initialization
- Calls `firmware_run()` with core-specific logic
- Keep register access/HAL code out of portable firmware (shared headers)

### CMake Configuration

Projects inherit from the root `CMakePresets.json` which sets:
- Generator: Ninja
- Toolchain: `gcc-arm-none-eabi.cmake` (cross-compilation for STM32)
- Build types: Debug/Release via presets
- Compile commands exported to `.json` for IDE integration

## Git Workflow

The repository uses standard GitHub Pull Requests with CI testing. GitHub Actions runs tests and cross-builds on every PR. Manual trigger is also available in the workflow.
