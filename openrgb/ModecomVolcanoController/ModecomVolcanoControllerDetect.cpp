/*---------------------------------------------------------*\
| ModecomVolcanoControllerDetect.cpp                        |
|                                                           |
|   Modecom Volcano Lanparty RGB (0C45:0820). Speaks the    |
|   EVision protocol with green and blue swapped.           |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <hidapi.h>
#include "DetectionManager.h"
#include "RGBController_ModecomVolcano.h"

DetectedControllers DetectModecomVolcano(hid_device_info* info, const std::string& name)
{
    DetectedControllers detected_controllers;
    hid_device*         dev = hid_open_path(info->path);

    if(dev)
    {
        EVisionKeyboardController* controller = new EVisionKeyboardController(dev, info->path, name);

        detected_controllers.push_back(new RGBController_ModecomVolcano(controller, dev));
    }

    return(detected_controllers);
}

REGISTER_HID_DETECTOR_IP("Modecom Volcano Lanparty RGB", DetectModecomVolcano, 0x0C45, 0x0820, 1, 0xFF1C);
