#!/bin/sh
set -eu

script_dir=$(CDPATH= cd "$(dirname "$0")" && pwd)
build_only=0

if [ "${1:-}" = "--build-only" ]; then
    build_only=1
elif [ "$#" -ne 0 ]; then
    echo "Usage: $0 [--build-only]" >&2
    exit 2
fi

"$script_dir/build-release-all.sh"

cm4_elf="$script_dir/CM4/build/Release/LVA_FlightControlModule_CM4.elf"
cm7_elf="$script_dir/CM7/build/Release/LVA_FlightControlModule_CM7.elf"

if [ ! -f "$cm4_elf" ] || [ ! -f "$cm7_elf" ]; then
    echo "Expected CM4 and CM7 Release ELF files were not produced." >&2
    exit 1
fi

if [ "$build_only" -eq 1 ]; then
    echo "Release builds complete; skipping flash."
    exit 0
fi

if ! command -v STM32_Programmer_CLI >/dev/null 2>&1; then
    echo "STM32_Programmer_CLI was not found on PATH." >&2
    echo "Install STM32CubeProgrammer and add its bin directory to PATH." >&2
    exit 1
fi

programmer=$(command -v STM32_Programmer_CLI)

"$programmer" -c port=SWD -w "$cm4_elf" -v
"$programmer" -c port=SWD -w "$cm7_elf" -v -rst

echo "CM4 and CM7 Release images flashed and verified."
