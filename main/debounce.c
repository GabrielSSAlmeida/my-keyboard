#include "debounce.h"
#include "esp_timer.h"

typedef int64_t debounce_time;

static debounce_time last_change_time[N_ROWS][N_COLS] = {0};

bool debounce(const uint8_t current[N_ROWS][N_COLS],
                        const uint8_t last[N_ROWS][N_COLS] , 
                        uint8_t filtered[N_ROWS][N_COLS])
{

    bool stable_change = false;
    debounce_time now = esp_timer_get_time() / 1000; // In miliseconds

    for (size_t row = 0; row < N_ROWS; row++)
    {
        for (size_t col = 0; col < N_COLS; col++)
        {

            if (current[row][col] != last[row][col]){
                last_change_time[row][col] = now;
            } else{
                debounce_time last_time = last_change_time[row][col];

                if (now - last_time >= DEBOUNCE && filtered[row][col] != current[row][col]){
                    stable_change = true;
                    filtered[row][col] = current[row][col];
                }
            }
        }
    }

    return stable_change;
}