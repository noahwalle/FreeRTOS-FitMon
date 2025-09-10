/*
 * Buttons HAL Header
 * Mark Day, Noah Walle, Nicholas Dewhurst
 * ENCE464 2025
 */

#ifndef BUTTON_HAL_H
#define BUTTON_HAL_H

#include <stdbool.h>

#define UP_BUT_NORMAL       false
#define DOWN_BUT_NORMAL     false
#define LEFT_BUT_NORMAL     true
#define RIGHT_BUT_NORMAL    true

void buttonInitHAL(void);

bool buttonUpRead(void);
bool buttonDownRead(void);
bool buttonLeftRead(void);
bool buttonRightRead(void);
#endif //BUTTON_HAL_H