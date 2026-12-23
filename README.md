# volcano-rgb

RGB lighting for the Modecom Volcano Lanparty RGB keyboard (USB `0c45:0820`) on Linux.
OpenRGB does not list this keyboard. Protocol from
[adzierzanowski/volcano](https://github.com/adzierzanowski/volcano).

    volcano-rgb                        # window with a colour picker ("Keyboard RGB" in the launcher)
    volcano-rgb color red              # or RRGGBB
    volcano-rgb color 00ffff --mode breath
    volcano-rgb mode stream
    volcano-rgb rainbow on
    volcano-rgb brightness 2           # 0-4
    volcano-rgb speed 3                # 0-4
    volcano-rgb key w red a red s red d red
    volcano-rgb off

Needs Python 3 (PyQt6 for the window). If the hidraw device is not writable it
re-runs itself with `sudo -n`.

## OpenRGB

See [openrgb/](openrgb/README.md).

## Status and licence

Written with an AI assistant (Claude). Tested on one keyboard under Linux
(CachyOS); not tested on Windows or macOS. GPL-2.0-or-later, see [LICENSE](LICENSE).
