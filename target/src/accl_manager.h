/*
 * accl_manager.h
 *
 * Created on: 23/03/2022
 * Author: Matt Suter
 * 
 * Modified by Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
 *
 *  FitnessThur9-1
 */

#ifndef ACCL_MANAGER_H
#define ACCL_MANAGER_H

#include <stdint.h>
#include <stdbool.h>

#include "FreeRTOS.h"
#include "queue.h"

typedef struct vector3 {
    int16_t x;
    int16_t y;
    int16_t z;
} vector3_t;

// Queue handle for acceleration data
extern QueueHandle_t accel_queue;

void acclInit(void);

// RTOS task for implementing acclProcess
void acclProcessTask(void* arg);

// RTOS task for implementing acclGet
void accelTask(void* arg);

// Returns the average values of the accelerometer buffers (x, y, z)
vector3_t acclGet(void);

// Writes the accelerometer data into an averaging buffer
void acclProcess(void);

#endif /* ACCL_MANAGER_H */
