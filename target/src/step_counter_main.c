/*********************************************************
 * step_counter_main.c - Main for the
 * ENCE361 step counter project
 *
 * Created on: 23/03/2022
 * Authors: Matthew Suter, Daniel Rabbidge, Timothy Preston-Marshall
 *
 * Modified by Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
*********************************************************/

// Comment this out to disable serial plotting
#define SERIAL_PLOTTING_ENABLED

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

#include "driverlib/sysctl.h"

#include "FreeRTOS.h"
#include "task.h"

#ifdef SERIAL_PLOTTING_ENABLED
#include "comms.h"
#endif

#include "accl_manager.h"
#include "display_manager.h"
#include "input_manager.h"
#include "workout.h"


/**********************************************************
 * Constants and types
 **********************************************************/
#define SERIAL_PLOTTING_ENABLED 

#define PRIORITY_ACCL_PROCESS_TASK          2
#define PRIORITY_ACCL_TASK                  3
#define PRIORITY_WORKOUT_TASK               3
#define PRIORITY_WORKOUT_GOAL_REACHED_TASK  3
#define PRIORITY_DISPLAY_TASK               4
#define PRIORITY_COMMS_TASK                 1
#define PRIORITY_BUTTONS_TASK               2
#define PRIORITY_RESET_TASK                 2
#define PRIORITY_BUTTONS_UPDATE_TASK        3
#define PRIORITY_SWITCH_UPDATE_TASK         2
#define PRIORITY_SWITCH_STATE_UPDATE_TASK   3
#define PRIORITY_GOAL_POLL_TASK             2
#define PRIORITY_GOAL_UPDATE_TASK           3

#define STACK_ACCL_PROCESS_TASK          128
#define STACK_ACCL_TASK                  128
#define STACK_WORKOUT_TASK               512
#define STACK_WORKOUT_GOAL_REACHED_TASK  512
#define STACK_DISPLAY_TASK               128
#define STACK_COMMS_TASK                 256
#define STACK_BUTTONS_TASK               128
#define STACK_RESET_TASK                 128
#define STACK_BUTTONS_UPDATE_TASK        128
#define STACK_SWITCH_UPDATE_TASK         128
#define STACK_SWITCH_STATE_UPDATE_TASK   128
#define STACK_GOAL_POLL_TASK             128
#define STACK_GOAL_UPDATE_TASK           128

/*******************************************
 *      Forward Declarations
 *******************************************/
static void clockInit(void);

/***********************************************************
 * Main Loop
 ***********************************************************/

int main(void)
{
    // Init libs
    clockInit();
    displayInit();
    btnInit();
    workoutInit();

    #ifdef SERIAL_PLOTTING_ENABLED
    commsInit();
    #endif // SERIAL_PLOTTING_ENABLED

    // FreeRTOS run
    xTaskCreate(&acclProcessTask,       "Acceleration Processing", STACK_ACCL_PROCESS_TASK,         NULL,   PRIORITY_ACCL_PROCESS_TASK,         NULL);
    xTaskCreate(&accelTask,             "Acceleration Publisher",  STACK_ACCL_TASK,                 NULL,   PRIORITY_ACCL_TASK,                 NULL);
    xTaskCreate(&workoutTask,           "Workout Logic",           STACK_WORKOUT_TASK,              NULL,   PRIORITY_WORKOUT_TASK,              NULL);
    xTaskCreate(&workoutGoalReachedTask,"Goal Reached",            STACK_WORKOUT_GOAL_REACHED_TASK, NULL,   PRIORITY_WORKOUT_GOAL_REACHED_TASK, NULL);
    xTaskCreate(&displayTask,           "display",                 STACK_DISPLAY_TASK,              NULL,   PRIORITY_DISPLAY_TASK,              NULL);
    xTaskCreate(&buttonTask,            "Button task",             STACK_BUTTONS_TASK,              NULL,   PRIORITY_BUTTONS_TASK,              NULL);
    xTaskCreate(&resetTask,             "Reset task",              STACK_RESET_TASK,                NULL,   PRIORITY_RESET_TASK,                NULL);
    xTaskCreate(&btnUpdateStateTask,    "Button State Update",     STACK_BUTTONS_UPDATE_TASK,       NULL,   PRIORITY_BUTTONS_UPDATE_TASK,       NULL);
    xTaskCreate(&switchUpdateTask,      "switch task",             STACK_SWITCH_UPDATE_TASK,        NULL,   PRIORITY_SWITCH_UPDATE_TASK,        NULL);
    xTaskCreate(&switchStateUpdateTask, "switch State Update",     STACK_SWITCH_STATE_UPDATE_TASK,  NULL,   PRIORITY_SWITCH_STATE_UPDATE_TASK,  NULL);
    xTaskCreate(&workoutGoalPollTask,   "ADC Processing",          STACK_GOAL_POLL_TASK,            NULL,   PRIORITY_GOAL_POLL_TASK,            NULL);
    xTaskCreate(&workoutGoalUpdateTask, "ADC Logic",               STACK_GOAL_UPDATE_TASK,          NULL,   PRIORITY_GOAL_UPDATE_TASK,          NULL);
    #ifdef SERIAL_PLOTTING_ENABLED
    xTaskCreate(&commsTask,             "comms",                   STACK_COMMS_TASK,                NULL,   PRIORITY_COMMS_TASK,                NULL);
    #endif // SERIAL_PLOTTING_ENABLED
    vTaskStartScheduler();
    return 0; // Should never reach here
}

void vAssertCalled( const char * pcFile, unsigned long ulLine ) {
    (void)pcFile; // unused
    (void)ulLine; // unused
    while (true);
}

/***********************************************************
 * Initialisation functions
 ***********************************************************/
static void clockInit(void)
{
    // Set the clock rate to 80 MHz
    SysCtlClockSet (SYSCTL_SYSDIV_2_5 | SYSCTL_USE_PLL | SYSCTL_OSC_MAIN |
                   SYSCTL_XTAL_16MHZ);
}