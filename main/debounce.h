#ifndef _DEBOUNCE_H_
#define _DEBOUNCE_H_

#include "keymap.h"

#define DEBOUNCE 15 // ms

bool debounce(const uint8_t current[N_ROWS][N_COLS],
                        const uint8_t last[N_ROWS][N_COLS] , 
                        uint8_t filtered[N_ROWS][N_COLS]);

#endif