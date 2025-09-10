/*********************************************************
 * mutex.c - for critical sections and shared data handling
 *
 * Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
*********************************************************/

#include "mutex.h"

SemaphoreHandle_t mutexInit(void) {
    return xSemaphoreCreateMutex();
}

void mutexLock(SemaphoreHandle_t mutex) {
    xSemaphoreTake(mutex, (portMAX_DELAY));
}

void mutexUnlock(SemaphoreHandle_t mutex) {
    xSemaphoreGive(mutex);
}