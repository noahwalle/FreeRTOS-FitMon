/*
 * average.h - average buffer module interface
 * Mark Day, Noah Walle, Nicholas Dewhurst
 * ENCE464 2025
 */

#ifndef AVERAGE_H_
#define AVERAGE_H_

#include <stdint.h>

typedef struct average average_t;

average_t* averageInit(uint8_t size);
int32_t averageGet(average_t* buffer);
int averageGetBufferSize(average_t* buffer);
void averageWrite(average_t* buffer, int32_t entry);
int32_t averageRead(average_t* buffer);
void averageFree(average_t** buffer);

#endif //AVERAGE_H_