#include "usb_descriptors.h"

/************* TinyUSB descriptors ****************/

#define TUSB_DESC_TOTAL_LEN      (TUD_CONFIG_DESC_LEN + CFG_TUD_HID * TUD_HID_DESC_LEN)

/**
 * @brief HID report descriptor
 *
 * Keyboard description
 */
const uint8_t hid_report_descriptor[] = {
    TUD_HID_REPORT_DESC_KEYBOARD(HID_REPORT_ID(HID_ITF_PROTOCOL_KEYBOARD))
};


/**
 * @brief String descriptor
 */
const char *hid_string_descriptor[5] = {
    // array of pointer to string descriptors
   (char[]){0x16, 0x04},  // 0: is supported language is Portuguese BR (0x0416)
    "Gabriel Almeida USB",             // 1: Manufacturer
    "Keyboard G.A. Device",      // 2: Product
    "123456",              // 3: Serials, should use chip ID
    "HID interface - My Keyboard",  // 4: HID
};

/**
 * @brief Configuration descriptor
 *
 * This is a simple configuration descriptor that defines 1 configuration and 1 HID interface
 */
const uint8_t hid_configuration_descriptor[] = {
    // Config number, interface count, string index, total length, attribute, power in mA
    TUD_CONFIG_DESCRIPTOR(
        1,
        ITF_NUM_TOTAL,
        0,
        TUSB_DESC_TOTAL_LEN,
        TUSB_DESC_CONFIG_ATT_SELF_POWERED, // TODO: Add TUSB_DESC_CONFIG_ATT_REMOTE_WAKEUP later
        100
    ),

    // Interface number, string index, boot protocol, report descriptor len, EP In address, size & polling interval
    TUD_HID_DESCRIPTOR(
        ITF_NUM_HID, 
        4, 
        HID_ITF_PROTOCOL_KEYBOARD,  // or use HID_ITF_PROTOCOL_KEYBOARD to enable the Boot Protocol
        sizeof(hid_report_descriptor), 
        (0x80 | 0x01), // IN direction and endpoint 1
        16, // Max endpoint size
        10 // Max polling interval
    ),
};


const uint8_t  *get_report_descriptor(void){
    return hid_report_descriptor;
}


const uint8_t  *get_hid_config_descriptor(void){
    return hid_configuration_descriptor;
}

const char **get_string_descriptor(void){
    return hid_string_descriptor;
}
uint8_t get_string_descriptor_count(void)
{
    return sizeof(hid_string_descriptor) /
           sizeof(hid_string_descriptor[0]);
}