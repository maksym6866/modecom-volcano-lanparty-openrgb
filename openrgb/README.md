# OpenRGB with the Modecom Volcano Lanparty RGB

Upstream OpenRGB does not detect this keyboard (request:
<https://gitlab.com/CalcProgrammer1/OpenRGB/-/work_items/6008>).
`ModecomVolcanoController/` adds it on top of OpenRGB's EVision keyboard code:
USB ID, 87-key layout, green/blue swapped (confirmed by eye 2026-12-23), speed range.

    ./build.sh                       # result: OpenRGB/build/openrgb

To change the lighting without sudo, install the udev rule, then replug the keyboard:

    sudo install -m644 60-modecom-volcano-lanparty-rgb.rules /etc/udev/rules.d/
    sudo udevadm control --reload

## Sending it upstream

`upstream.diff` is the change against OpenRGB `a4d6ce2`. It was written by an AI
(Claude). OpenRGB's CONTRIBUTING.md says AI-generated submissions are generally
not permitted and that you must understand and have vetted what you submit, so
say how it was made if you send it. Colours and single keys were checked on one
keyboard.
