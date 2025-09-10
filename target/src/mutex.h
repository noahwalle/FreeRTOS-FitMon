/*********************************************************
 * mutex.h- for critical sections and shared data handling
 *
 * Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
*********************************************************/

#ifndef MUTEX_H
#define MUTEX_H

#include <stdint.h>
#include "FreeRTOS.h"
#include <semphr.h>

SemaphoreHandle_t mutexInit(void);
void mutexLock(SemaphoreHandle_t m);
void mutexUnlock(SemaphoreHandle_t m);

#endif // MUTEX_H