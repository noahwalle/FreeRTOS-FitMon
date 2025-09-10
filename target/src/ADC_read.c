/*
 * 
 * ADC_read.c - interrupt-driven ADC interface that samples with AIN0
 * Adapted from ADCdemo1.c by P.J. Bones (UCECE)
 * 
 * Modified by Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
 * 
*/

#include "ADC_read.h"

#include "HAL/ADC_HAL.h"

#include "average.h"
#include "mutex.h"

#include "FreeRTOS.h"
#include "task.h"
#include "message_buffer.h"
#include "assert.h"

/******************************************************************************
 * Constants
 *****************************************************************************/
#define ADC_BUFFER_SIZE     10
#define ADC_ID              1
#define RATE_IO_HZ          75
#define STEP_GOAL_ROUNDING  100
#define POT_SCALE_COEFF     20000/4095 // in steps, adjusting to account for the potentiometer's maximum possible reading

/*****************************************************************************
 * Static variables and helper functions
 ****************************************************************************/
static average_t* ADC_buffer;
static SemaphoreHandle_t ADC_buffer_mutex;
static MessageBufferHandle_t adc_value_buf;
static void ADCCallback(uint32_t ADC_value);

void ADCInit(void)
{
    ADCHALRegister(ADC_ID, ADCCallback);
    ADC_buffer = averageInit(ADC_BUFFER_SIZE);
    ADC_buffer_mutex = mutexInit();
    adc_value_buf = xMessageBufferCreate(averageGetBufferSize(ADC_buffer) * sizeof(uint32_t));
}

void ADCPoll(void)
{
    ADCHALStartConversion(ADC_ID);
}

uint32_t ADCReadAvg(void)
{
    return averageGet(ADC_buffer);
}

void ADCWrite(void)
{
    static uint32_t ADC_value = 0;
    xMessageBufferReceive(adc_value_buf, &ADC_value, sizeof(ADC_value), portMAX_DELAY);
    mutexLock(ADC_buffer_mutex);
    averageWrite(ADC_buffer, ADC_value);
    mutexUnlock(ADC_buffer_mutex);
}


// Stores the ADC value in the average object.
// is called when ADC interupt is triggered
static void ADCCallback(uint32_t ADC_value)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    xMessageBufferSendFromISR(adc_value_buf, &ADC_value, sizeof(ADC_value), &xHigherPriorityTaskWoken);
#ifndef TESTING
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken); 
#endif
}