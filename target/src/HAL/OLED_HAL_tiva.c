/*
 * OLED HAL Tiva
 * Mark Day, Noah Walle, Nicholas Dewhurst
 * ENCE464 2025
 */

#include "OLED_HAL.h"

#include "OrbitOLED/OrbitOLEDInterface.h"

//*****************************************************************************
// Constants
//*****************************************************************************
#define DISPLAY_WIDTH 16

//*****************************************************************************
// Functions
//*****************************************************************************
void OLEDHALInit(void)
{
    OLEDInitialise();
}

void OLEDHALDisplayLine(char* in_str, uint8_t row, textAlignment_t alignment)
{
    // Get the length of the string, but prevent it from being more than 16 chars long
    uint8_t in_str_length = 0;
    while (in_str[in_str_length] != '\0' && in_str_length < DISPLAY_WIDTH) {
        in_str_length++;
    }

    // Create a 16-char long array to write to
    uint8_t i = 0;
    char to_draw[DISPLAY_WIDTH+1]; // Must be one character longer to account for EOFs
    for (i = 0; i < DISPLAY_WIDTH; i++) {
        to_draw[i] = ' ';
    }
    to_draw[DISPLAY_WIDTH] = '\0'; // Set the last character to EOF

    // Set the starting position based on the alignment specified
    uint8_t start_pos = 0;
    switch (alignment) {
    case OLED_HAL_ALIGN_LEFT:
        start_pos = 0;
        break;
    case OLED_HAL_ALIGN_CENTER:
        start_pos = (DISPLAY_WIDTH - in_str_length) /  2;
        break;
    case OLED_HAL_ALIGN_RIGHT:
        start_pos = (DISPLAY_WIDTH - in_str_length);
        break;
    }

    // Copy the string we were given onto the 16-char row
    for (i = 0; i < in_str_length; i++) {
        to_draw[i + start_pos] = in_str[i];
    }

    OLEDStringDraw (to_draw, 0, row);
}

size_t OLEDHALGetDisplayWidth(void)
{
    return DISPLAY_WIDTH;
}