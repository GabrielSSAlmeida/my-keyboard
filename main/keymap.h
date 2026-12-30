#pragma once

#include <stdint.h>
#include "class/hid/hid_device.h"

#define N_COLS 3
#define N_ROWS 3
#define MAX_SIMULTANEOUS_KEYS 6


static const uint8_t keymaps[][N_ROWS][N_COLS] = {

    [0] = {
        {HID_KEY_A,  HID_KEY_B,   HID_KEY_C},
        {HID_KEY_D,  HID_KEY_E,    HID_KEY_F},
        {HID_KEY_G,  HID_KEY_H,    HID_KEY_I},
    }
};