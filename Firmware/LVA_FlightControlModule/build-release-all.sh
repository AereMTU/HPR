#!/bin/sh
set -eu

script_dir=$(CDPATH= cd "$(dirname "$0")" && pwd)

build_core() {
    (cd "$script_dir/$1" && cmake --preset "$2" && cmake --build --preset "$2")
}

build_core CM4 Release
build_core CM7 Release
