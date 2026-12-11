#!/bin/sh
set -eu

script_dir=$(CDPATH= cd "$(dirname "$0")" && pwd)
cd "$script_dir/CM7"
cmake --preset Release
cmake --build --preset Release
