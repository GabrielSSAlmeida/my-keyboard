#include <stdio.h>
#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "tinyusb_hid.h"
#include "debounce.h"

// static const char *TAG = "keyboard.c";

/* 
GPIO1 = Col 0
GPIO2 = Col 1
GPIO3 = Col 2 
*/
static const int col_pins[] = {GPIO_NUM_1, GPIO_NUM_2, GPIO_NUM_3};

/* 
GPIO4 = Row 0
GPIO5 = Row 1
GPIO6 = Row 2
*/
static const int row_pins[] = {GPIO_NUM_4, GPIO_NUM_5, GPIO_NUM_6};

uint64_t configure_bitmask(const int *pins, int len){
    uint64_t bit_mask = 0;
    for (size_t pin = 0; pin < len; pin++)
        bit_mask |= (1ULL << pins[pin]);
    
    return bit_mask;
}

void set_bulk_level(const int *pins, int len, int level){
    for (size_t pin = 0; pin < len; pin++)
        gpio_set_level(pins[pin], level);
}

esp_err_t initial_setup(){
    esp_err_t ret = ESP_OK;

    // Bit masks
    uint64_t row_bit_mask = configure_bitmask(row_pins, N_ROWS);
    uint64_t col_bit_mask = configure_bitmask(col_pins, N_COLS);

    // Rows -> pull up
    gpio_config_t row_config = {
        .pin_bit_mask = row_bit_mask,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ret = gpio_config(&row_config);
    if (ret != ESP_OK) {
        return ret;
    }

    // Columns -> open-drain and starts with 1 (button released)
    gpio_config_t col_config = {
        .pin_bit_mask = col_bit_mask,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ret = gpio_config(&col_config);
    if (ret != ESP_OK) {
        return ret;
    }
    
    set_bulk_level(col_pins, N_COLS, 1);

    return ret;
}

esp_err_t keyboard_scan(uint8_t current[N_ROWS][N_COLS]){
    int ret = ESP_OK;

    for (size_t col = 0; col < N_COLS; col++) {
        ret = gpio_set_level(col_pins[col], 0);
        if (ret)
            return ret;
        vTaskDelay(pdMS_TO_TICKS(1));
        
        for (size_t row = 0; row < N_ROWS; row++) {
            // Pin level 0 is equal to "Key Pressed"
            // but, 1 is the logic value to it.
            current[row][col] = !gpio_get_level(row_pins[row]);
        }

        ret = gpio_set_level(col_pins[col], 1);
        if (ret)
            return ret;
    }

    return ret;
}

void app_main(void)
{
    ESP_ERROR_CHECK(initial_setup());

    ESP_ERROR_CHECK(tinyusb_hid_init());

    uint8_t previous[N_ROWS][N_COLS] = {0};
    uint8_t current[N_ROWS][N_COLS] = {0};
    uint8_t filtered[N_ROWS][N_COLS] = {0};

    while(true){

        if (!tud_mounted()) { // Wait to HID be available to use
            vTaskDelay(pdMS_TO_TICKS(10));
            continue;
        }

        memset(current, 0, sizeof(current));  // Reset for each scan
        ESP_ERROR_CHECK(keyboard_scan(current));

        // Debouncer (It changes the filtered matrix)
        bool filtered_has_changes = debounce(current, previous, filtered);

        
        if (filtered_has_changes) {
            ESP_ERROR_CHECK(send_matrix_report(filtered));
        }

        memcpy(previous, current, sizeof(current)); // Update the 'previous' matrix
        
        vTaskDelay(pdMS_TO_TICKS(1));
    }
}
