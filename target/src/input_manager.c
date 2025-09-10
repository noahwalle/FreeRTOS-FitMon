/*
 * input_manager.c - Modifies the device's state according to the user's button and switch input
 * Created on: 31/03/2022
 * Author: Daniel Rabbidge
 *
 * Modified by Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
 */
#include "input_manager.h"

#include "display_manager.h"
#include "buttons.h"
#include "switch.h"
#include "mutex.h"
#include "workout.h"

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include <stdio.h>

//********************************************************
// Constants and static vars
//********************************************************
#define LONG_PRESS_CYCLES 20
#define DEBUG_STEP_INCREMENT 100
#define DEBUG_STEP_DECREMENT 500

static QueueHandle_t button_q;
static QueueHandle_t switch_q;

// Add a binary semaphore for synchronization
static SemaphoreHandle_t reset_semaphore;

static bool switch_status;
SemaphoreHandle_t switch_status_mutex;
static bool debug_mode;
SemaphoreHandle_t debug_mode_mutex;
//********************************************************
// Init buttons and switch I/O handlers
//********************************************************
void btnInit(void)
{
    buttonsInit();
    switchInit();
    button_q = xQueueCreate(10, sizeof(enum but_names));
    switch_q = xQueueCreate(10, sizeof(bool));
    debug_mode = false;
    debug_mode_mutex = mutexInit();
    switch_status = true;
    switch_status_mutex = mutexInit();

    // Initialize the reset semaphore
    reset_semaphore = xSemaphoreCreateBinary();
}

void buttonTask(void *arg)
{
    (void)arg;
    TickType_t wake_time = xTaskGetTickCount();

    while (1) {
        buttonsUpdate();

        for (enum but_names button = 0; button < NUM_BUTS; button++) {
            if (buttonCheck(button) == PUSHED)
                xQueueSend(button_q, &button, portMAX_DELAY);
        }
        vTaskDelayUntil(&wake_time, pdMS_TO_TICKS(20));
    }
}

//********************************************************
// Run at a fixed rate, modifies the device's state depending on button presses
//********************************************************
void btnUpdateStateTask(void *arg)
{
    (void)arg; // Unused parameter
    enum but_names button;

    while (1) {
        if (xQueueReceive(button_q, &button, portMAX_DELAY) == pdTRUE) {
            switch (button) {
                case UP:
                    if (getDebugMode()) {
                        // TEST MODE OPERATION
                        workoutSetStepsTaken(workoutGetStepsTaken() + DEBUG_STEP_INCREMENT);
                    } else {
                        // NORMAL OPERATION: Toggle display units
                        displayCycleUnits();
                    }
                    break;

                case DOWN:
                    if (getDebugMode()) {
                        // TEST MODE OPERATION: Decrement steps
                        if (workoutGetStepsTaken() >= DEBUG_STEP_DECREMENT) {
                            workoutSetStepsTaken(workoutGetStepsTaken() - DEBUG_STEP_DECREMENT);
                        } else {
                            workoutSetStepsTaken(0);
                        }
                    } else {
                        // NORMAL OPERATION: Handle goal setting and long press
                        if (displayGetMode() == DISPLAY_GOAL) {
                            workoutGoalSetCurrent(workoutGoalGetNew());
                        }

                        // Signal the resetTask to unblock
                        xSemaphoreGive(reset_semaphore);
                    }
                    break;

                case LEFT:
                    // Cycle display mode forward
                    displayCycleModeForwards();
                    break;

                case RIGHT:
                    // Cycle display mode backward
                    displayCycleModeBackwards();
                    break;

                default:
                    break;
            }
        }
    }
}

// Modify resetTask to wait on the semaphore
void resetTask(void* arg)
{
    uint8_t counter;
    char counter_str[] = " ";

    for (;;) {
        // Wait for the semaphore to be given
        if (xSemaphoreTake(reset_semaphore, portMAX_DELAY) == pdTRUE) {
            vTaskDelay(pdMS_TO_TICKS(1000));
            counter = 3;
            while (isDown(DOWN)) {
                counter_str[0] = '0' + counter;
                displaySetFlashMessage(counter_str);

                if (counter <= 0) {
                    workoutReset();
                    displaySetFlashMessage("Reset!");
                    vTaskDelay(pdMS_TO_TICKS(1000));
                    displayResetFlashMessage();
                    break;
                }

                vTaskDelay(pdMS_TO_TICKS(1000));
                counter--;
            }

            // Reset the counter if the button is released
            counter = 0;
            displayResetFlashMessage();
        }
    }
}

void switchUpdateTask(void *arg)
{
    (void)arg;

    while (1) {
        switchUpdate();
        bool switch_up = switchIsUp();
        xQueueSend(switch_q, &switch_up, portMAX_DELAY);

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

void switchStateUpdateTask(void *arg)
{
    (void)arg; // Unused parameter

    while (1) {
        bool switch_up;
        if (xQueueReceive(switch_q, &switch_up, portMAX_DELAY) == pdTRUE) {
            // Enable/Disable test mode
            if (getSwitchStatus()) {
                setDebugMode(switch_up ? true : false);
            } else {
                setDebugMode(switch_up ? false : true);
            }
        }
    }
}

void setSwitchStatus(bool status) {
    mutexLock(switch_status_mutex);
    switch_status = status;
    mutexUnlock(switch_status_mutex);
}

bool getSwitchStatus(void) {
    return switch_status;
}

void setDebugMode(bool mode) {
    mutexLock(debug_mode_mutex);
    debug_mode = mode;
    mutexUnlock(debug_mode_mutex);
}

bool getDebugMode(void) {
    return debug_mode;
}