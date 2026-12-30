#ifndef _USB_DESCRIPTORS_H_
#define _USB_DESCRIPTORS_H_



#include "tusb.h"
#include "class/hid/hid_device.h"

enum {
    ITF_NUM_HID = 0,
    ITF_NUM_TOTAL
};

const uint8_t  *get_report_descriptor(void);
const uint8_t  *get_hid_config_descriptor(void);
const char **get_string_descriptor(void);
uint8_t get_string_descriptor_count(void);


#endif