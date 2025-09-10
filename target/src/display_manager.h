/*********************************************************
 * display_manager.h - display manager interface
 *
 * Created on: 23/03/2022
 * Author: Matthew Suter
 *
 * Modified by Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
*********************************************************/

#ifndef DISPLAY_MANAGER_H_
#define DISPLAY_MANAGER_H_

#include <stdint.h>
#include <stdbool.h>

typedef enum displayMode {
    DISPLAY_STEPS = 0,
    DISPLAY_DISTANCE,
    DISPLAY_GOAL,
    DISPLAY_NUM_STATES, // Automatically enumerates to the number of display states there can be
} displayMode_t;

typedef enum displayUnits {
    DISPLAY_UNITS_SI = 0,       // Steps  /km
    DISPLAY_UNITS_ALTERNATE,    // Percent/miles
    DISPLAY_UNITS_NUM,
} displayUnits_t;

void displayInit(void);
void displayTask(void* arg);
void displayUpdate(uint16_t seconds_elapsed);

void displaySetFlashMessage(const char *message);
void displayResetFlashMessage(void);

void displaySetMode(displayMode_t mode);
void displayCycleModeForwards(void);
void displayCycleModeBackwards(void);
displayMode_t displayGetMode(void);
void displaySetUnits(displayUnits_t units);
void displayCycleUnits(void);
displayUnits_t displayGetUnits(void);

#endif /* DISPLAY_MANAGER_H_ */
