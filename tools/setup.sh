#!/usr/bin/env bash
# One-shot toolchain setup for esp32 / esp32s3 / esp32c3 builds of this project.
# Usage: tools/setup.sh            (then: . tools/env.sh <target>)
set -euo pipefail

IDF_VERSION=v5.0.1                         # the blobs in components/ come from this release
IDF_PATH_DIR="${IDF_PATH_DIR:-$HOME/esp/esp-idf-$IDF_VERSION}"

# 1. ESP-IDF v5.0.1 with compilers for all three chips
if [ ! -d "$IDF_PATH_DIR" ]; then
  git clone --depth 1 --branch "$IDF_VERSION" --recursive --shallow-submodules \
    https://github.com/espressif/esp-idf.git "$IDF_PATH_DIR"
fi
"$IDF_PATH_DIR/install.sh" esp32,esp32s3,esp32c3
# IDF 5.0's requirement check breaks with newer setuptools / ruamel.yaml (seen on Python 3.12+)
( set +u; . "$IDF_PATH_DIR/export.sh" >/dev/null && python -m pip install -q 'setuptools<70' 'ruamel.yaml<0.18' )

# 2. Rust: nightly for the C3 (RISC-V), Espressif's "esp" toolchain for ESP32/S3 (Xtensa)
command -v rustup >/dev/null || { echo "install rustup first: https://rustup.rs" >&2; exit 1; }
rustup toolchain install nightly --component rust-src
command -v espup >/dev/null || cargo install espup --locked
espup install --targets esp32,esp32s3

echo "done. build with: . tools/env.sh esp32c3 && idf.py -DCOMPONENTS=main build"
