/*
 * ADC HAL Header
 * Mark Day, Noah Walle, Nicholas Dewhurst
 * ENCE464 2025
 */

#ifndef ADC_HAL_H
#define ADC_HAL_H

#include <stdint.h>

typedef void(*ADC_complete_callback_t)(uint32_t);

void ADCHALRegister(uint8_t id, ADC_complete_callback_t callback);
void ADCHALStartConversion(uint8_t id);
#endif // ADC_HAL_H