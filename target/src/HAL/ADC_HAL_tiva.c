/*
 * ADC HAL Tiva
 * Mark Day, Noah Walle, Nicholas Dewhurst
 * ENCE464 2025
 */

#include "ADC_HAL.h"

#include <stdbool.h>
#include <stddef.h>

#include "inc/hw_memmap.h"
#include "driverlib/adc.h"
#include "driverlib/sysctl.h"

//*****************************************************************************
// Constants
//*****************************************************************************
#define ADC_SEQUENCE_NUM 3
#define ADC_PRIORITY 0
#define ADC_PROGRAMMABLE_STEP 0

//*****************************************************************************
// Forward Declarations
//*****************************************************************************
static void ADCIntHandler(void);

//*****************************************************************************
// Global Variables
//*****************************************************************************
static ADC_complete_callback_t ADCCallback = NULL;

//*****************************************************************************
// functions
//*****************************************************************************
void ADCHALRegister(uint8_t id, ADC_complete_callback_t callback)
{

    ADCCallback = callback;
    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0)) {
        continue;
    }
    
    ADCSequenceConfigure(ADC0_BASE, ADC_SEQUENCE_NUM, ADC_TRIGGER_PROCESSOR, ADC_PRIORITY);
    ADCSequenceStepConfigure(ADC0_BASE, ADC_SEQUENCE_NUM, ADC_PROGRAMMABLE_STEP, ADC_CTL_CH0 | ADC_CTL_IE | ADC_CTL_END);
    ADCSequenceEnable(ADC0_BASE, ADC_SEQUENCE_NUM);

    ADCIntRegister(ADC0_BASE, ADC_SEQUENCE_NUM, &ADCIntHandler);
    ADCIntEnable(ADC0_BASE, ADC_SEQUENCE_NUM);

}

void ADCHALStartConversion(uint8_t id)
{
    ADCProcessorTrigger(ADC0_BASE, ADC_SEQUENCE_NUM);
}

static void ADCIntHandler(void)
{
	uint32_t ADCValue;
	ADCSequenceDataGet(ADC0_BASE, ADC_SEQUENCE_NUM, &ADCValue);
        if (ADCCallback != NULL) {
        ADCCallback(ADCValue);
    }
	ADCIntClear(ADC0_BASE, ADC_SEQUENCE_NUM);
}
