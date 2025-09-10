/*********************************************************
 * display_manager.c - Handles drawing to the device's screen,
 * given its current state
 *
 * Created on: 23/03/2022
 * Author: Matthew Suter
 *
 * Modified by Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
*********************************************************/
#include "display_manager.h"

#include <stdlib.h>
#include <string.h>
#include "utils/ustdlib.h"

#include "HAL/OLED_HAL.h"

#include "accl_manager.h"
#include "mutex.h"
#include "workout.h"

#include "freeRTOS.h"
#include "task.h"

//********************************************************
// Constants and static vars
//********************************************************
#define RATE_SYSTICK_HZ 1000
#define KM_TO_MILES 62/100 // Multiply by 0.6215 to convert, this should be good enough
#define MS_TO_KMH 36/10
#define TIME_UNIT_SCALE 60
#define RATE_DISPLAY_UPDATE_HZ 5
#define M_PER_STEP 9 / 10

#define TIME_STR "Time:"
#define DIST_STR "Dist:"
#define SPEED_STR "Speed"
#define KM_STR "km"
#define MI_STR "mi"

static displayMode_t display_mode;
static SemaphoreHandle_t display_mode_mutex;
static displayUnits_t display_units;
static SemaphoreHandle_t display_units_mutex;
static char* flash_message;
static SemaphoreHandle_t flash_message_mutex;
static bool message_flag;
static size_t display_width;

/*******************************************
 *      Local prototypes
 *******************************************/
static void displayValue(char* prefix, char* suffix, uint32_t value, uint8_t row, bool thousands_formatting);
static void displayTime(uint16_t time, uint8_t row);
static void displayEmptyLine(uint8_t row);

/*******************************************
 *      Global functions
 *******************************************/
// Init the screen library
void displayInit(void)
{
    OLEDHALInit();
    display_width = OLEDHALGetDisplayWidth();
    display_mode = DISPLAY_STEPS; 
    display_mode_mutex = mutexInit();
    display_units = DISPLAY_UNITS_SI;
    display_units_mutex = mutexInit();
    flash_message = calloc(display_width + 1, sizeof(char));
    flash_message_mutex = mutexInit();
    message_flag = false;
}

void displayTask(void* arg)
{

    while(1) {
        vTaskDelay(pdMS_TO_TICKS(RATE_SYSTICK_HZ / RATE_DISPLAY_UPDATE_HZ));
        displayUpdate(workoutGetElapsedTime());
    }
}

// Update the display, called on a loop 
void displayUpdate(uint16_t seconds_elapsed)
{
    // Check for flash message override
    if (message_flag) {
        displayEmptyLine(0);
        mutexLock(flash_message_mutex);
        OLEDHALDisplayLine(flash_message, 1, OLED_HAL_ALIGN_CENTER);
        mutexUnlock(flash_message_mutex);
        displayEmptyLine(2);
        return;
    }

    unsigned long steps_taken = workoutGetStepsTaken();
    uint32_t current_goal = workoutGoalGetCurrent();
    char to_draw[display_width+1]; // Must be one character longer to account for EOFs
    mutexLock(display_mode_mutex);
    switch (display_mode) {
    case DISPLAY_STEPS:
        displayEmptyLine(0);
        if (displayGetUnits() == DISPLAY_UNITS_SI) {
            displayValue("", "steps", steps_taken, 1, false);
        } else {
            displayValue("", "% of goal", steps_taken * 100 / current_goal, 1, false);
        }
        displayTime(seconds_elapsed, 2);
        break;
    case DISPLAY_DISTANCE:
        displayTime(seconds_elapsed, 1);
        uint32_t travelled_m = (steps_taken * 9 + 5 ) / 10;

        // Protection against division by zero
        uint16_t speed;
        if (seconds_elapsed != 0) {
            speed = (travelled_m / seconds_elapsed) * MS_TO_KMH; // in km/h
        } else {
            speed = travelled_m * MS_TO_KMH; // if zero seconds elapsed, act as if it's at least one
        }

        if (displayGetUnits() == DISPLAY_UNITS_SI) {
            displayValue(DIST_STR, KM_STR, travelled_m, 0, true);
            displayValue(SPEED_STR, "kph", speed, 2, false);
        } else {
            displayValue(DIST_STR, MI_STR, travelled_m * KM_TO_MILES, 0, true);
            displayValue(SPEED_STR, "mph", speed * KM_TO_MILES, 2, false);
        }

        break;
    case DISPLAY_GOAL:
        OLEDHALDisplayLine("Set goal:", 0, OLED_HAL_ALIGN_CENTER);
        displayValue("Current:", "", current_goal, 2, false);

        // Display the step/distance preview
        uint32_t new_goal = workoutGoalGetNew();
        uint16_t distance = new_goal * M_PER_STEP;
        if (displayGetUnits() != DISPLAY_UNITS_SI) {
            distance = distance * KM_TO_MILES;
        }

        // if <10 km/miles, use a decimal point. Otherwise display whole units (to save space)
        if (distance < 10*1000) {
            usnprintf(to_draw, display_width + 1, "%u stps/%d.%01d%s", new_goal, distance / 1000, (distance % 1000)/100, displayGetUnits() == DISPLAY_UNITS_SI ? KM_STR : MI_STR);
        } else {
            usnprintf(to_draw, display_width + 1, "%u stps/%d%s", new_goal, distance / 1000, displayGetUnits() == DISPLAY_UNITS_SI ? KM_STR : MI_STR);
        }

        OLEDHALDisplayLine(to_draw, 1, OLED_HAL_ALIGN_CENTER);

        break;
    case DISPLAY_NUM_STATES:
        break;
    }
    mutexUnlock(display_mode_mutex);
}

// Flash a message onto the screen, overriding everything else
void displaySetFlashMessage(const char *message) {
    mutexLock(flash_message_mutex);
    // Copy the message into the allocated buffer
    strncpy(flash_message, message, display_width);
    mutexUnlock(flash_message_mutex);
    message_flag = true;
}

void displayResetFlashMessage(void)
{
    message_flag = false;
}

/*******************************************
 *      Getter and Setter Functions
 *******************************************/
void displaySetMode(displayMode_t mode)
{
    mutexLock(display_mode_mutex);
    display_mode = mode;
    mutexUnlock(display_mode_mutex);
}

void displayCycleModeForwards(void)
{
    mutexLock(display_mode_mutex);
    display_mode = (display_mode + 1) % DISPLAY_NUM_STATES;
    mutexUnlock(display_mode_mutex);
}

void displayCycleModeBackwards(void)
{
    mutexLock(display_mode_mutex);
    if (display_mode > 0) {
        display_mode = display_mode - 1;
    } else {
        display_mode = DISPLAY_NUM_STATES - 1;
    }
    mutexUnlock(display_mode_mutex);
}

displayMode_t displayGetMode(void)
{
    displayMode_t return_val;
    mutexLock(display_mode_mutex);
    return_val = display_mode;
    mutexUnlock(display_mode_mutex);
    return return_val;
}

void displaySetUnits(displayUnits_t units)
{
    mutexLock(display_units_mutex);
    display_units = units;
    mutexUnlock(display_units_mutex);
}

void displayCycleUnits(void)
{
    mutexLock(display_units_mutex);
    display_units = (display_units + 1) % DISPLAY_UNITS_NUM;
    mutexUnlock(display_units_mutex);
}

displayUnits_t displayGetUnits(void)
{
    displayUnits_t return_val;
    mutexLock(display_units_mutex);
    return_val = display_units;
    mutexUnlock(display_units_mutex);
    return return_val;
}

/*******************************************
 *      Local Functions
 *******************************************/

// Display a value, with a prefix and suffix
// Can optionally divide the value by 1000, to mimic floats without actually having to use them
static void displayValue(char* prefix, char* suffix, uint32_t value, uint8_t row, bool thousands_formatting)
{
    char to_draw[display_width+1]; // Must be one character longer to account for EOFs

    if (thousands_formatting) {
        // Print a number/1000 to 3dp, with decimal point
        usnprintf(to_draw, display_width + 1, "%s %d.%03d %s", prefix, value / 1000, value % 1000, suffix);
    } else {
        usnprintf(to_draw, display_width + 1, "%s %d %s", prefix, value, suffix); // Can use %4d if we want uniform spacing
    }

    OLEDHALDisplayLine(to_draw, row, OLED_HAL_ALIGN_CENTER);
}

// Display a given number of seconds, formatted as mm:ss or hh:mm:ss
static void displayTime(uint16_t time, uint8_t row)
{
    char to_draw[display_width+1]; // Must be one character longer to account for EOFs
    uint16_t minutes = (time / TIME_UNIT_SCALE) % TIME_UNIT_SCALE;
    uint16_t seconds = time % TIME_UNIT_SCALE;
    uint16_t hours =   time / (TIME_UNIT_SCALE * TIME_UNIT_SCALE);

    if (hours == 0) {
        usnprintf(to_draw, display_width + 1, "%s %01d:%02d", TIME_STR, minutes, seconds);
    } else {
        usnprintf(to_draw, display_width + 1, "%s %01d:%02d:%02d", TIME_STR, hours, minutes, seconds);
    }

    OLEDHALDisplayLine(to_draw, row, OLED_HAL_ALIGN_CENTER);
}

static void displayEmptyLine(uint8_t row)
{
    OLEDHALDisplayLine("", row, OLED_HAL_ALIGN_CENTER);
}