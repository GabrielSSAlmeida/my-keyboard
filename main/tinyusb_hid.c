#include "tinyusb_hid.h"

static const char *TAG = "tinyusb_hid.h";
/* Flag to indicate if the host has suspended the USB bus */
// static bool suspended = false;
/* Flag of possibility to Wakeup Host via Remote Wakeup feature */
// static bool wakeup_host = false;



esp_err_t tinyusb_hid_init(void){
    esp_err_t ret = ESP_OK;

    ESP_LOGI(TAG, "USB initialization");
    tinyusb_config_t tusb_cfg = TINYUSB_DEFAULT_CONFIG();

    tusb_cfg.descriptor.device = NULL;
    tusb_cfg.descriptor.full_speed_config = get_hid_config_descriptor();
    tusb_cfg.descriptor.string = get_string_descriptor();
    tusb_cfg.descriptor.string_count = get_string_descriptor_count();

    ret = tinyusb_driver_install(&tusb_cfg);
    if (ret != ESP_OK) {
        return ret;
    }

    ESP_LOGI(TAG, "USB initialization DONE");

    return ret;
}

esp_err_t hid_keyboard_report(uint8_t keycode[MAX_SIMULTANEOUS_KEYS])
{
    if (!tud_hid_keyboard_report(HID_ITF_PROTOCOL_KEYBOARD, 0, keycode))
    {
        return ESP_FAIL;
    }

    return ESP_OK;
}

/**
 * @brief Scan the filtered matrix to send all keys pressed in the same HID report
 *  @note It can send at most  MAX_SIMULTANEOUS_KEYS at time
 */
esp_err_t send_matrix_report(uint8_t filtered[N_ROWS][N_COLS]){
    uint8_t keycode[MAX_SIMULTANEOUS_KEYS] = {0};
    uint8_t count = 0;

    for (size_t row = 0; row < N_ROWS; row++)
    {
        for (size_t col = 0; col < N_COLS; col++)
        {
            if (filtered[row][col] == 1 && count < MAX_SIMULTANEOUS_KEYS)
                keycode[count++] = keymaps[0][row][col];
        }
    }

    return hid_keyboard_report(keycode);
}



/********* TinyUSB HID callbacks ***************/

// TODO: implement Remote Wake up later
/* void tud_suspend_cb(bool remote_wakeup_en)
{
    ESP_LOGI(TAG, "USB device suspended");
    suspended = true;
    if (remote_wakeup_en) {
        ESP_LOGI(TAG, "Remote wakeup available, press the button to wake up the Host");
        wakeup_host = true;
    } else {
        ESP_LOGI(TAG, "Remote wakeup not available");
    }
} */

// ERROR: esp_tinyusb version 3 and later defines `tud_suspend_cb` internally. Remove the definition from your application code and handle the suspend event in `tinyusb_config_t::event_cb`.
/* void tud_suspend_cb(bool remote_wakeup_en)
{
    (void) remote_wakeup_en;
    ESP_LOGI(TAG, "USB Suspend");
} */

// ERROR: esp_tinyusb version 3 and later defines `tud_resume_cb` internally. Remove the definition from your application code and handle the resume event in `tinyusb_config_t::event_cb`.
/* void tud_resume_cb(void)
{
    ESP_LOGI(TAG, "USB device resumed");
    // suspended = false;
} */

// Invoked when received GET HID REPORT DESCRIPTOR request
// Application return pointer to descriptor, whose contents must exist long enough for transfer to complete
uint8_t const *tud_hid_descriptor_report_cb(uint8_t instance)
{
    // We use only one interface and one HID report descriptor, so we can ignore parameter 'instance'
    return get_report_descriptor();
}

// Invoked when received GET_REPORT control request
// Application must fill buffer report's content and return its length.
// Return zero will cause the stack to STALL request
uint16_t tud_hid_get_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type, uint8_t *buffer, uint16_t reqlen)
{
    (void) instance;
    (void) report_id;
    (void) report_type;
    (void) buffer;
    (void) reqlen;

    return 0;
}

// Invoked when received SET_REPORT control request or
// received data on OUT endpoint ( Report ID = 0, Type = 0 )
void tud_hid_set_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type, uint8_t const *buffer, uint16_t bufsize)
{
}
