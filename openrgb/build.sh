#!/usr/bin/env bash
# Build OpenRGB with the Modecom Volcano Lanparty RGB keyboard added.
# Needs Qt (5 or 6), libusb, hidapi and mbedTLS 3 or 2 - see ../README.md
set -euo pipefail
cd "$(dirname "$(readlink -f "$0")")"
COMMIT=a4d6ce2   # OpenRGB master this was written against
if [ ! -d OpenRGB ]; then
    git clone --filter=blob:none https://gitlab.com/CalcProgrammer1/OpenRGB.git
    git -C OpenRGB checkout -q "$COMMIT"
fi
rm -rf OpenRGB/Controllers/ModecomVolcanoController
cp -r ModecomVolcanoController OpenRGB/Controllers/
# start clean: with precompiled headers a rebuild parses the old binary as source
rm -rf OpenRGB/build
mkdir -p OpenRGB/build
cd OpenRGB/build
QMAKE=${QMAKE:-$(command -v qmake6 || command -v qmake-qt5 || command -v qmake)}
"$QMAKE" ../OpenRGB.pro CONFIG-=precompile_header
make -j"${JOBS:-$(nproc)}"
