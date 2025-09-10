/*
 * average.c - average buffer module
 * Mark Day, Noah Walle, Nicholas Dewhurst
 * ENCE464 2025
 */

#include "average.h"

#include <stdlib.h>
#include <string.h>

#define DEFAULT_BUFFER_SIZE_LIMIT 20

typedef struct average {
	int r_index;
	int w_index;
	uint8_t size;
	int32_t list[DEFAULT_BUFFER_SIZE_LIMIT];
} average_t;

average_t* averageInit(uint8_t size)
{
	average_t* buffer = malloc(sizeof(average_t));
	buffer->r_index = 0;
	buffer->w_index = 0;
	buffer->size = size;
	memset(buffer->list, 0, sizeof(buffer->list));
	return buffer;
}

int averageGetBufferSize(average_t* buffer)
{
	return buffer->size;
}

void averageWrite(average_t* buffer, int32_t entry)
{
	if (buffer->w_index >= buffer->size)
	{
		buffer->w_index = 0;
	}
	buffer->list[buffer->w_index++] = entry;
}

int32_t averageRead(average_t* buffer)
{
	if (buffer->r_index >= buffer->size)
	{
		buffer->r_index = 0;
	}
	return buffer->list[buffer->r_index++];
}

int32_t averageGet(average_t* buffer)
{
	int32_t sum = 0;
	for (int i = 0; i < buffer->size; i++)
	{
		sum = sum + buffer->list[i];
	}
	return sum / buffer->size;
}

void averageFree(average_t** buffer)
{
    free(*buffer);
    *buffer = NULL;
}
