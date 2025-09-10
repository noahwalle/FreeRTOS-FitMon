/*
 * Switch HAL Header
 * Mark Day, Noah Walle, Nicholas Dewhurst
 * ENCE464 2025
 */

#ifndef SWITCH_HAL_H
#define SWITCH_HAL_H

#include <stdbool.h>

#define SW1_NORMAL  false

void switchHALInit(void);
bool switchHALValue(void);

#endif // SWICTH_HAL_H