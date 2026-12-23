/*---------------------------------------------------------*\
| RGBController_ModecomVolcano.cpp                          |
|                                                           |
|   Modecom Volcano Lanparty RGB (0C45:0820). Speaks the    |
|   EVision protocol with green and blue swapped.           |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <cstring>
#include "RGBController_ModecomVolcano.h"

#define NA              0xFFFFFFFF
#define TABLE_SIZE      (7 * EVISION_KB_MAX_PACKET_SIZE)

static unsigned int volcano_matrix[6][18] =
    {
      {  0, NA,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, NA, 13, 14, 15 },
      { 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, NA, 30, 31, 32 },
      { 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, NA, 47, 48, 49 },
      { 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, NA, 62, NA, NA, NA, NA },
      { 63, NA, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, NA, 74, NA, NA, 75, NA },
      { 76, 77, 78, NA, NA, NA, 79, NA, NA, NA, 80, 81, 82, 83, NA, 84, 85, 86 }
    };

static const struct { const char* name; unsigned int slot; } volcano_keys[] =
{
    { "Key: Escape", 0 },
    { "Key: F1", 1 },
    { "Key: F2", 2 },
    { "Key: F3", 3 },
    { "Key: F4", 4 },
    { "Key: F5", 5 },
    { "Key: F6", 6 },
    { "Key: F7", 7 },
    { "Key: F8", 8 },
    { "Key: F9", 9 },
    { "Key: F10", 10 },
    { "Key: F11", 11 },
    { "Key: F12", 12 },
    { "Key: Print Screen", 14 },
    { "Key: Scroll Lock", 15 },
    { "Key: Pause/Break", 16 },
    { "Key: `", 21 },
    { "Key: 1", 22 },
    { "Key: 2", 23 },
    { "Key: 3", 24 },
    { "Key: 4", 25 },
    { "Key: 5", 26 },
    { "Key: 6", 27 },
    { "Key: 7", 28 },
    { "Key: 8", 29 },
    { "Key: 9", 30 },
    { "Key: 0", 31 },
    { "Key: -", 32 },
    { "Key: =", 33 },
    { "Key: Backspace", 34 },
    { "Key: Insert", 35 },
    { "Key: Home", 36 },
    { "Key: Page Up", 37 },
    { "Key: Tab", 42 },
    { "Key: Q", 43 },
    { "Key: W", 44 },
    { "Key: E", 45 },
    { "Key: R", 46 },
    { "Key: T", 47 },
    { "Key: Y", 48 },
    { "Key: U", 49 },
    { "Key: I", 50 },
    { "Key: O", 51 },
    { "Key: P", 52 },
    { "Key: [", 53 },
    { "Key: ]", 54 },
    { "Key: \\ (ANSI)", 55 },
    { "Key: Delete", 56 },
    { "Key: End", 57 },
    { "Key: Page Down", 58 },
    { "Key: Caps Lock", 63 },
    { "Key: A", 64 },
    { "Key: S", 65 },
    { "Key: D", 66 },
    { "Key: F", 67 },
    { "Key: G", 68 },
    { "Key: H", 69 },
    { "Key: J", 70 },
    { "Key: K", 71 },
    { "Key: L", 72 },
    { "Key: ;", 73 },
    { "Key: '", 74 },
    { "Key: Enter", 76 },
    { "Key: Left Shift", 84 },
    { "Key: Z", 86 },
    { "Key: X", 87 },
    { "Key: C", 88 },
    { "Key: V", 89 },
    { "Key: B", 90 },
    { "Key: N", 91 },
    { "Key: M", 92 },
    { "Key: ,", 93 },
    { "Key: .", 94 },
    { "Key: /", 95 },
    { "Key: Right Shift", 97 },
    { "Key: Up Arrow", 99 },
    { "Key: Left Control", 105 },
    { "Key: Left Windows", 106 },
    { "Key: Left Alt", 107 },
    { "Key: Space", 108 },
    { "Key: Right Alt", 109 },
    { "Key: Right Fn", 110 },
    { "Key: Menu", 111 },
    { "Key: Right Control", 113 },
    { "Key: Left Arrow", 119 },
    { "Key: Down Arrow", 120 },
    { "Key: Right Arrow", 121 }
};

/**------------------------------------------------------------------*\
    @name Modecom Volcano Lanparty RGB
    @category Keyboard
    @type USB
    @save :robot:
    @direct :x:
    @effects :white_check_mark:
    @detectors DetectModecomVolcano
    @comment
\*-------------------------------------------------------------------*/

RGBController_ModecomVolcano::RGBController_ModecomVolcano(EVisionKeyboardController* controller_ptr, hid_device* dev_handle)
    : RGBController_EVisionKeyboard(controller_ptr)
{
    dev         = dev_handle;
    vendor      = "Modecom";
    description = "Modecom Volcano Lanparty RGB Keyboard";

    /*-----------------------------------------------------*\
    | The keyboard's speed runs from 4 (slow) to 0 (fast)   |
    \*-----------------------------------------------------*/
    for(std::size_t i = 0; i < modes.size(); i++)
    {
        if(modes[i].flags & MODE_FLAG_HAS_SPEED)
        {
            modes[i].speed_min  = 4;
            modes[i].speed      = 2;
        }
    }

    /*-----------------------------------------------------*\
    | Replace the generic layout made by the base class     |
    \*-----------------------------------------------------*/
    zones.clear();
    leds.clear();
    SetupZones();
}

void RGBController_ModecomVolcano::SetupZones()
{
    zone new_zone;

    new_zone.name       = "Keyboard";
    new_zone.type       = ZONE_TYPE_MATRIX;
    new_zone.leds_min   = 87;
    new_zone.leds_max   = 87;
    new_zone.leds_count = 87;
    new_zone.matrix_map.Set(6, 18, (unsigned int *)&volcano_matrix);
    zones.push_back(new_zone);

    for(unsigned int i = 0; i < 87; i++)
    {
        led new_led;

        new_led.name    = volcano_keys[i].name;
        new_led.value   = volcano_keys[i].slot;
        leds.push_back(new_led);
    }

    SetupColors();
}

void RGBController_ModecomVolcano::DeviceUpdateLEDs()
{
    unsigned char color_data[TABLE_SIZE] = {};

    for(std::size_t i = 0; i < leds.size(); i++)
    {
        unsigned int offset     = 3 * leds[i].value;

        color_data[offset + 0]  = RGBGetRValue(colors[i]);
        color_data[offset + 1]  = RGBGetBValue(colors[i]);
        color_data[offset + 2]  = RGBGetGValue(colors[i]);
    }

    Send(EVISION_KB_COMMAND_BEGIN, 0, 0, NULL);

    for(unsigned int offset = 0; offset < TABLE_SIZE; offset += EVISION_KB_MAX_PACKET_SIZE)
    {
        Send(EVISION_KB_COMMAND_WRITE_CUSTOM_COLOR_DATA, EVISION_KB_MAX_PACKET_SIZE, offset, &color_data[offset]);
    }

    Send(EVISION_KB_COMMAND_END, 0, 0, NULL);
}

void RGBController_ModecomVolcano::DeviceUpdateMode()
{
    const mode&     active  = modes[active_mode];
    RGBColor        color   = active.colors.empty() ? 0 : active.colors[0];

    unsigned char   parameters[8];

    parameters[0]   = active.value;
    parameters[1]   = active.brightness;
    parameters[2]   = active.speed;
    parameters[3]   = active.direction & 1;
    parameters[4]   = (active.color_mode == MODE_COLORS_RANDOM);
    parameters[5]   = RGBGetRValue(color);
    parameters[6]   = RGBGetBValue(color);
    parameters[7]   = RGBGetGValue(color);

    Send(EVISION_KB_COMMAND_BEGIN, 0, 0, NULL);
    Send(EVISION_KB_COMMAND_SET_PARAMETER, sizeof(parameters), EVISION_KB_PARAMETER_MODE, parameters);
    Send(EVISION_KB_COMMAND_END, 0, 0, NULL);
}

/*---------------------------------------------------------*\
| Send one packet and wait for the keyboard to echo it.     |
| Without waiting, a packet that follows a mode change is   |
| lost.                                                     |
\*---------------------------------------------------------*/
void RGBController_ModecomVolcano::Send
    (
    unsigned char           command,
    unsigned char           size,
    unsigned short          offset,
    const unsigned char*    data
    )
{
    unsigned char   usb_buf[64];
    unsigned char   reply[64];
    unsigned short  checksum    = 0;

    memset(usb_buf, 0x00, sizeof(usb_buf));

    usb_buf[0x00]   = 0x04;
    usb_buf[0x03]   = command;
    usb_buf[0x04]   = size;
    usb_buf[0x05]   = offset & 0xFF;
    usb_buf[0x06]   = offset >> 8;

    if(size > 0)
    {
        memcpy(&usb_buf[0x08], data, size);
    }

    for(unsigned int i = 0x03; i < sizeof(usb_buf); i++)
    {
        checksum += usb_buf[i];
    }

    usb_buf[0x01]   = checksum & 0xFF;
    usb_buf[0x02]   = checksum >> 8;

    hid_write(dev, usb_buf, sizeof(usb_buf));

    /*-----------------------------------------------------*\
    | Key presses arrive on the same device, skip them      |
    \*-----------------------------------------------------*/
    for(unsigned int i = 0; i < 50; i++)
    {
        int length = hid_read_timeout(dev, reply, sizeof(reply), 500);

        if(length <= 0 || memcmp(reply, usb_buf, 4) == 0)
        {
            break;
        }
    }
}
