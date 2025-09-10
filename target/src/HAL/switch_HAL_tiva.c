/*
 * Switch HAL Tiva
 * Mark Day, Noah Walle, Nicholas Dewhurst
 * ENCE464 2025
 */

#include "switch_HAL.h"

#include <stdint.h>

#include "inc/hw_memmap.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"

//*****************************************************************************
// Constants
//*****************************************************************************
#define SW1_PERIPH      SYSCTL_PERIPH_GPIOA
#define SW1_PORT_BASE   GPIO_PORTA_BASE
#define SW1_PIN         GPIO_PIN_7

//*****************************************************************************
// Functions
//*****************************************************************************
void switchHALInit(void)
{
    SysCtlPeripheralEnable(SW1_PERIPH);
    GPIOPinTypeGPIOInput(SW1_PORT_BASE, SW1_PIN);
    GPIOPadConfigSet(SW1_PORT_BASE, SW1_PIN, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPD);
}

bool switchHALValue(void)
{
    return(GPIOPinRead(SW1_PORT_BASE, SW1_PIN) == SW1_PIN);
}