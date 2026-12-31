#!/bin/sh
# Runs the same steps as "Build and activate" in README.md.
set -e
cd "$(dirname "$0")"

cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX=/usr -DKDE_INSTALL_USE_QT_SYS_PATHS=ON
cmake --build build/release --parallel 3
sudo cmake --install build/release
