# Modecom Volcano Lanparty RGB keyboard: OpenRGB support and Linux tool

RGB lighting for the Modecom Volcano Lanparty RGB keyboard (USB `0c45:0820`) on Linux.
OpenRGB does not list this keyboard. Protocol from
[adzierzanowski/volcano](https://github.com/adzierzanowski/volcano).

## Install

The commands are for Arch-based distributions, where this was tested.

    sudo pacman -S --needed git python python-pyqt6
    git clone https://github.com/maksym6866/modecom-volcano-lanparty-openrgb.git
    cd modecom-volcano-lanparty-openrgb
    mkdir -p ~/.local/bin
    ln -sf "$PWD/modecom-volcano-lanparty-rgb" ~/.local/bin/modecom-volcano-lanparty-rgb

Let your user control the keyboard without root:

    sudo install -m644 openrgb/60-modecom-volcano-lanparty-rgb.rules /etc/udev/rules.d/
    sudo udevadm control --reload
    sudo udevadm trigger --subsystem-match=hidraw --action=add

Then try `modecom-volcano-lanparty-rgb color red`. If the command is not found, add
`~/.local/bin` to your `PATH`. Keep the cloned folder, the command links to it.

For OpenRGB as well (compiling takes a few minutes):

    sudo pacman -S --needed base-devel qt6-base qt6-tools libusb hidapi mbedtls3
    ./openrgb/build.sh
    ln -sf "$PWD/openrgb/OpenRGB/build/openrgb" ~/.local/bin/openrgb

## Use

    modecom-volcano-lanparty-rgb                        # window with a colour picker ("Keyboard RGB" in the launcher)
    modecom-volcano-lanparty-rgb color red              # or RRGGBB
    modecom-volcano-lanparty-rgb color 00ffff --mode breath
    modecom-volcano-lanparty-rgb mode stream
    modecom-volcano-lanparty-rgb rainbow on
    modecom-volcano-lanparty-rgb brightness 2           # 0-4
    modecom-volcano-lanparty-rgb speed 3                # 0-4
    modecom-volcano-lanparty-rgb key w red a red s red d red
    modecom-volcano-lanparty-rgb off

Without the udev rule it re-runs itself with `sudo -n`, which only works with
passwordless sudo.

## OpenRGB

See [openrgb/](openrgb/README.md).

## Status and licence

Written with an AI assistant (Claude). Tested on one keyboard under Linux
(CachyOS); not tested on Windows or macOS. GPL-2.0-or-later, see [LICENSE](LICENSE).
