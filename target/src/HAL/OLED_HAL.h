/*
 * OLED HAL HEADER
 * Mark Day, Noah Walle, Nicholas Dewhurst
 * ENCE464 2025
 */

#ifndef OLED_HAL_H
#define OLED_HAL_H

#include <stdint.h>
#include <string.h>

typedef enum {
    OLED_HAL_ALIGN_LEFT = 0,
    OLED_HAL_ALIGN_CENTER,
    OLED_HAL_ALIGN_RIGHT,
} textAlignment_t;

void OLEDHALInit(void);
void OLEDHALDisplayLine(char* in_str, uint8_t row, textAlignment_t alignment);
size_t OLEDHALGetDisplayWidth(void);

#endif // SWICTHES_HAL_H