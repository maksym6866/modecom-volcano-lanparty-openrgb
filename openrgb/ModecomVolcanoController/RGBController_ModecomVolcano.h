/*---------------------------------------------------------*\
| RGBController_ModecomVolcano.h                            |
|                                                           |
|   Modecom Volcano Lanparty RGB (0C45:0820). Speaks the    |
|   EVision protocol with green and blue swapped.           |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include "RGBController_EVisionKeyboard.h"

class RGBController_ModecomVolcano : public RGBController_EVisionKeyboard
{
public:
    RGBController_ModecomVolcano(EVisionKeyboardController* controller_ptr, hid_device* dev_handle);

    void        SetupZones();
    void        DeviceUpdateLEDs();
    void        DeviceUpdateMode();

private:
    hid_device*                 dev;

    void        Send
                    (
                    unsigned char           command,
                    unsigned char           size,
                    unsigned short          offset,
                    const unsigned char*    data
                    );
};
