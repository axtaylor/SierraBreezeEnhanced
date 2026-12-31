#!/bin/sh
# Runs the same step as "Uninstall" in README.md.
set -e
cd "$(dirname "$0")"

if [ ! -f build/release/install_manifest.txt ]; then
    echo "No installation found in build/release. Run ./install.sh first, then try again." >&2
    exit 1
fi
sudo cmake --build build/release --target uninstall
