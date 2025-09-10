/**********************************************************
 * workout.c - workout application logic module
 *
 * Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
 *********************************************************/

#include "workout.h"

#include "mutex.h"
#include "ADC_read.h"
#include "display_manager.h"
#include "accl_manager.h"

#include "FreeRTOS.h"
#include "task.h"
#include "message_buffer.h"
#include "queue.h"

#include <math.h>

#define STEP_THRESHOLD_HIGH 270
#define STEP_THRESHOLD_LOW 235

#define MAX_POT_VALUE 4095
#define MAX_GOAL 20000
#define STEP_GOAL_ROUNDING 100
#define STEP_MIN_GOAL 100
#define TARGET_DISTANCE_DEFAULT 1000

static int32_t new_goal; // Value from the potentiometer, processed to give a new goal
static int32_t current_goal;
static SemaphoreHandle_t current_goal_mutex;
static SemaphoreHandle_t new_goal_mutex; 

static uint32_t steps_taken;
static unsigned long workout_start_time;
static unsigned long workout_time;
static uint16_t seconds_since_reset;

static SemaphoreHandle_t steps_taken_mutex;
static SemaphoreHandle_t workout_start_time_mutex;
static SemaphoreHandle_t workout_time_mutex;
static SemaphoreHandle_t seconds_since_reset_mutex;

static SemaphoreHandle_t goal_reached_semaphore;

void workoutInit(void) {
    ADCInit();
    acclInit();
    steps_taken = 0;

    workout_start_time  = 0;
    workout_time        = 0;
    seconds_since_reset = 0;

    current_goal    = TARGET_DISTANCE_DEFAULT;
    new_goal        = TARGET_DISTANCE_DEFAULT;

    steps_taken_mutex           = mutexInit();
    workout_start_time_mutex    = mutexInit();
    workout_time_mutex          = mutexInit();
    current_goal_mutex          = mutexInit();
    new_goal_mutex              = mutexInit();
    seconds_since_reset_mutex   = mutexInit();
    goal_reached_semaphore      = xSemaphoreCreateBinary();
}

void workoutTask(void* arg) {
    (void)arg; // Unused parameter

    bool step_high = false;
    vector3_t acc;

    while (1) {
        if (xQueueReceive(accel_queue, &acc, portMAX_DELAY) == pdTRUE) {
            workoutIsStep(acc, &step_high);
            workoutGoalReached();
            workoutTime();
            workoutStartTime();
        }
    }
}

void workoutSetStepsTaken(uint32_t steps) {
    mutexLock(steps_taken_mutex);
    steps_taken = steps;
    mutexUnlock(steps_taken_mutex);
}

uint32_t workoutGetStepsTaken(void) {
    return steps_taken;
}

void workoutIsStep(vector3_t acc, bool* step_high) {
    uint16_t combined = sqrt(acc.x*acc.x + acc.y*acc.y + acc.z*acc.z);
    
    if (combined >= STEP_THRESHOLD_HIGH && *step_high == false) {
        *step_high = true;
        workoutSetStepsTaken(workoutGetStepsTaken() + 1); 
    } else if (combined <= STEP_THRESHOLD_LOW) {
        *step_high = false;
    }
}


void workoutSetStartTime(unsigned long current_time) {
    mutexLock(workout_start_time_mutex);
    workout_start_time = current_time;
    mutexUnlock(workout_start_time_mutex);
}

unsigned long workoutGetStartTime(void) {
    return workout_start_time;
}

void workoutStartTime(void) {
    if (workoutGetStepsTaken() >= 0 && workoutGetStartTime() == 0) {
        workoutSetStartTime(xTaskGetTickCount()/1000);
    }
}

void workoutTime(void) {
    mutexLock(workout_time_mutex);
    unsigned long current_time = xTaskGetTickCount() / 1000;
    unsigned long start_time = workoutGetStartTime();

    if (start_time != 0) {
        workout_time = current_time - start_time;
    } else {
        workout_time = 0; // Workout hasn't started yet
    }
    mutexUnlock(workout_time_mutex);
}

unsigned long workoutGetElapsedTime(void) {
    mutexLock(workout_time_mutex);
    unsigned long elapsed_time = workout_time;
    mutexUnlock(workout_time_mutex);
    return elapsed_time;
}

void workoutSetTimeSinceReset(uint16_t time) {
    mutexLock(seconds_since_reset_mutex);
    seconds_since_reset = time - workout_start_time;
    mutexUnlock(seconds_since_reset_mutex);
}

uint16_t workoutGetTimeSinceReset(void) {
    mutexLock(seconds_since_reset_mutex);
    uint16_t time = seconds_since_reset;
    mutexUnlock(seconds_since_reset_mutex);
    return time;
}

void workoutReset(void) {
    workoutSetStepsTaken(0);
    workoutSetStartTime(0);
    workoutGoalSetCurrent(TARGET_DISTANCE_DEFAULT);
}


void workoutGoalUpdateNew(void)
{
    mutexLock(new_goal_mutex);
    new_goal = ADCReadAvg() * MAX_GOAL / MAX_POT_VALUE; // Set the new goal value, scaling to give the desired range
    new_goal = (new_goal / STEP_GOAL_ROUNDING) * STEP_GOAL_ROUNDING; // Round down to the nearest 100 steps
    if (new_goal == 0) { // Prevent a goal of zero, instead setting to the minimum goal (this also makes it easier to test the goal-reaching code on a small but non-zero target)
        new_goal = STEP_MIN_GOAL;
    }
    mutexUnlock(new_goal_mutex);
}

void workoutGoalUpdateTask(void *args)
{
    while (1) {
        workoutGoalUpdateNew();
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

uint32_t workoutGoalGetNew(void)
{
    return new_goal;
}

uint32_t workoutGoalGetCurrent(void)
{
    return current_goal;
}

void workoutGoalSetCurrent(uint32_t goal)
{
    mutexLock(current_goal_mutex);
    current_goal = goal;
    mutexUnlock(current_goal_mutex);
}

void workoutGoalPollTask(void *args)
{
    while (1)
    {
        ADCPoll();
        ADCWrite();
        vTaskDelay(pdMS_TO_TICKS(30)); 
    }
}

void workoutGoalReached(void)
{
    mutexLock(steps_taken_mutex);
    if (workoutGetStepsTaken() == workoutGoalGetCurrent()) {
        xSemaphoreGive(goal_reached_semaphore);
    }
    mutexUnlock(steps_taken_mutex);
}

void workoutGoalReachedTask(void* arg)
{
    (void)arg;
    for (;;) {
        if(xSemaphoreTake(goal_reached_semaphore, portMAX_DELAY) == pdTRUE) {
            displaySetFlashMessage("Goal reached!");
            vTaskDelay(pdMS_TO_TICKS(1000));
            displayResetFlashMessage();
            while (workoutGetStepsTaken() == workoutGoalGetCurrent()) {
                vTaskDelay(pdMS_TO_TICKS(1000 / 20)); // check at at 20 Hz
            }
        }
    }
    
}
