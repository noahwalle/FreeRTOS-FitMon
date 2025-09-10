/*
 * 
 * ADC_read.h - handler for the ADC conversion complete interrupt.
 * Adapted from ADCdemo1.c by P.J. Bones (UCECE)
 * 
 * Modified by Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
 * 
*/

#ifndef ADC_READ_H
#define ADC_READ_H

#include <stdint.h>

void ADCInit (void);
void ADCPoll(void);
uint32_t ADCReadAvg(void);
void ADCWrite(void);

#endif // ADC_READ_H_
