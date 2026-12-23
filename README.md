# Modecom Volcano Lanparty RGB keyboard: OpenRGB support and Linux tool

RGB lighting for the Modecom Volcano Lanparty RGB keyboard (USB `0c45:0820`) on Linux.
OpenRGB does not list this keyboard. Protocol from
[adzierzanowski/volcano](https://github.com/adzierzanowski/volcano).

## Install

### 1. The `lanparty` command (any Linux distribution)

The commands need only Git and Python 3.

    git clone https://github.com/maksym6866/modecom-volcano-lanparty-openrgb.git
    cd modecom-volcano-lanparty-openrgb
    mkdir -p ~/.local/bin
    ln -sf "$PWD/lanparty" ~/.local/bin/lanparty

Keep the cloned folder, the command links to it. If `lanparty` is not found,
add `~/.local/bin` to your `PATH`.

### 2. Change the lighting without sudo (recommended)

This udev rule gives your account access to the keyboard's lighting controls:

    sudo install -m644 openrgb/60-modecom-volcano-lanparty-rgb.rules /etc/udev/rules.d/
    sudo udevadm control --reload
    sudo udevadm trigger --subsystem-match=hidraw --action=add

The rule relies on systemd-logind (or elogind). Now try `lanparty color red`.

### 3. The colour window (optional)

It needs PyQt6:

| Distribution | Command |
|---|---|
| Arch, CachyOS | `sudo pacman -S --needed python-pyqt6` |
| Debian, Ubuntu | `sudo apt install python3-pyqt6` |
| Fedora | `sudo dnf install python3-pyqt6` |

On other distributions, or if the package is missing, use a virtual environment
inside the cloned folder (Debian and Ubuntu need `python3-venv` for this):

    python3 -m venv .venv
    .venv/bin/pip install PyQt6
    .venv/bin/python lanparty

### 4. OpenRGB (optional)

Install the build tools. Arch, CachyOS:

    sudo pacman -S --needed git base-devel qt6-base qt6-tools libusb hidapi mbedtls3

Debian, Ubuntu:

    sudo apt install git build-essential qtbase5-dev qt5-qmake qtbase5-dev-tools qttools5-dev-tools libusb-1.0-0-dev libhidapi-dev pkgconf libmbedtls-dev

Fedora:

    sudo dnf install automake gcc-c++ git hidapi-devel libusbx-devel mbedtls-devel pkgconf qt5-qtbase-devel qt5-linguist

Then build, which takes a few minutes:

    ./openrgb/build.sh
    ln -sf "$PWD/openrgb/OpenRGB/build/openrgb" ~/.local/bin/openrgb

The build was tested on CachyOS only. The Debian and Fedora package lists come
from OpenRGB's own build guide. OpenRGB does not work with mbedTLS 4.

## Use

    lanparty                        # window with a colour picker ("Keyboard RGB" in the launcher)
    lanparty color red              # or RRGGBB
    lanparty color 00ffff --mode breath
    lanparty mode stream
    lanparty rainbow on
    lanparty brightness 2           # 0-4
    lanparty speed 3                # 0-4
    lanparty key w red a red s red d red
    lanparty off

Without the udev rule it re-runs itself with `sudo -n`, which only works with
passwordless sudo.

## OpenRGB

See [openrgb/](openrgb/README.md).

## Status and licence

Written with an AI assistant (Claude). Tested on one keyboard under Linux
(CachyOS); not tested on Windows or macOS. GPL-2.0-or-later, see [LICENSE](LICENSE).
