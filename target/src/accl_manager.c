/*
 * accl_manager.c
 *
 * Acceleration Manager
 * Original code by Matt Suter, Tim Preston-Marshall, Daniel Rabbidge
 * ENCE361 2022
 * 
 * Modified by Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
 *
 */

#include "accl_manager.h"

#include <math.h>

#include "HAL/accl_HAL.h"

#include "display_manager.h"
#include "mutex.h"
#include "average.h"

/*********************************************
 *         Constants
*********************************************/
#define STEP_THRESHOLD_HIGH     270
#define STEP_THRESHOLD_LOW      235
#define BUFFER_SIZE             20
#define ACCL_PROCESS_FREQ       200
#define ACCL_FREQ               50
#define ACCL_PROCESS_PERIOD_MS  1000 / ACCL_PROCESS_FREQ
#define ACCL_TASK_PERIOD_MS     1000 / ACCL_FREQ

/*********************************************
 * Constants and static vars
*********************************************/
static average_t* x_buffer;
static average_t* y_buffer;
static average_t* z_buffer;

static SemaphoreHandle_t x_buffer_mutex;
static SemaphoreHandle_t y_buffer_mutex;
static SemaphoreHandle_t z_buffer_mutex;

// Queue for acceleration data
QueueHandle_t accel_queue;

/*******************************************
 *      Local prototypes
 *******************************************/
static vector3_t acclDataGet(void);

/*******************************************
 *      RTOS Tasks
 *******************************************/
void acclProcessTask(void* arg)
{
    (void)arg;
    
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(ACCL_PROCESS_PERIOD_MS)); 
        acclProcess();
    }
}

void accelTask(void* arg)
{
    (void)arg;
    vector3_t acc;
    
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(ACCL_TASK_PERIOD_MS));
        acc = acclGet();
        xQueueSend(accel_queue, &acc, pdMS_TO_TICKS(10));
    }
}

/*******************************************
 *      Global functions
 *******************************************/
void acclInit(void)
{
    acclHALInit();
    
    x_buffer = averageInit(BUFFER_SIZE);
    y_buffer = averageInit(BUFFER_SIZE);
    z_buffer = averageInit(BUFFER_SIZE);

    x_buffer_mutex = mutexInit();
    y_buffer_mutex = mutexInit();
    z_buffer_mutex = mutexInit();
    
    accel_queue = xQueueCreate(10, sizeof(vector3_t));
}

void acclProcess(void)
{
    vector3_t acceleration = acclDataGet();

    mutexLock(x_buffer_mutex);
    mutexLock(y_buffer_mutex);
    mutexLock(z_buffer_mutex);

    averageWrite(x_buffer, acceleration.x);
    averageWrite(y_buffer, acceleration.y);
    averageWrite(z_buffer, acceleration.z);

    mutexUnlock(x_buffer_mutex);
    mutexUnlock(y_buffer_mutex);
    mutexUnlock(z_buffer_mutex);
}

vector3_t acclGet(void)
{
    return (vector3_t){
        .x = averageGet(x_buffer),
        .y = averageGet(y_buffer),
        .z = averageGet(z_buffer)
    };
}

/*******************************************
 *      Local Functions
 *******************************************/
static vector3_t acclDataGet(void)
{
    char from_accl[7];
    vector3_t acceleration;
    acclHALRead(from_accl);

    // Return 16-bit acceleration readings
    acceleration.x = (from_accl[2] << 8) | from_accl[1];
    acceleration.y = (from_accl[4] << 8) | from_accl[3];
    acceleration.z = (from_accl[6] << 8) | from_accl[5];
    return acceleration;
}