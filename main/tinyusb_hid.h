#ifndef _TINY_USB_HID_H_
#define _TINY_USB_HID_H_


#include "esp_log.h"
#include "tinyusb.h"
#include "tinyusb_default_config.h"
#include "usb_descriptors.h"
#include "keymap.h"

esp_err_t tinyusb_hid_init(void);
esp_err_t send_matrix_report(uint8_t filtered[N_ROWS][N_COLS]);


/********* TinyUSB HID callbacks ***************/
void tud_mount_cb(void);
void tud_umount_cb(void);
void tud_suspend_cb(bool remote_wakeup_en);
void tud_resume_cb(void);
uint8_t const *tud_hid_descriptor_report_cb(uint8_t instance);
uint16_t tud_hid_get_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type, uint8_t *buffer, uint16_t reqlen);
void tud_hid_set_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type, uint8_t const *buffer, uint16_t bufsize);

#endif