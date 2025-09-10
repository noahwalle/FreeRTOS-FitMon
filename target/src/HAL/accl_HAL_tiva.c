/*
 * Acceleration HAL Tiva
 * Mark Day, Noah Walle, Nicholas Dewhurst 
 * ENCE464 2025
 */

#include "accl_HAL.h"

#include <stdint.h>
#include <stdbool.h>

#include "inc/hw_memmap.h"
#include "driverlib/gpio.h"
#include "driverlib/i2c.h"
#include "driverlib/sysctl.h"
#include "driverlib/pin_map.h"

#include "../UC_libs/acc.h"
#include "../UC_libs/i2c_driver.h"

//*****************************************************************************
// Constants
//*****************************************************************************
#define BYTES 1
#define DISABLE 0x00

//*****************************************************************************
// Forward Declarations
//*****************************************************************************
static void acclHALWrite(char parameter, char value);


//*****************************************************************************
// Functions
//*****************************************************************************
void acclHALInit(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_I2C0);
    SysCtlPeripheralReset(SYSCTL_PERIPH_I2C0);

    GPIOPinTypeI2C(I2CSDAPort, I2CSDA_PIN);
    GPIOPinTypeI2CSCL(I2CSCLPort, I2CSCL_PIN);
    GPIOPinConfigure(I2CSCL);
    GPIOPinConfigure(I2CSDA);

    I2CMasterInitExpClk(I2C0_BASE, SysCtlClockGet(), true);
    
    GPIOPinTypeGPIOInput(ACCL_INT2Port, ACCL_INT2);

    // Initialize ADXL345 Acceleromter
    // set +-16g, 13 bit resolution, active low interrupts
    acclHALWrite(ACCL_DATA_FORMAT, (ACCL_RANGE_16G | ACCL_FULL_RES));
    acclHALWrite(ACCL_PWR_CTL, ACCL_MEASURE);
    acclHALWrite(ACCL_BW_RATE, ACCL_RATE_100HZ);
    acclHALWrite(ACCL_INT, DISABLE);

    acclHALWrite(ACCL_OFFSET_X, DISABLE);
    acclHALWrite(ACCL_OFFSET_Y, DISABLE);
    acclHALWrite(ACCL_OFFSET_Z, DISABLE);
}

void acclHALRead(char* from_accl)
{
    int bytes_to_read = 6;
    from_accl[0] = ACCL_DATA_X0;
    I2CGenTransmit(from_accl, bytes_to_read, READ, ACCL_ADDR);
}

static void acclHALWrite(char parameter, char value) {
    char to_accl[] = {parameter, value};  
    I2CGenTransmit(to_accl, BYTES, WRITE, ACCL_ADDR);
}