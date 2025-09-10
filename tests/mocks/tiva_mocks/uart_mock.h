#include "fff.h"
#include <stdbool.h>
#include <stdint.h>
#include "driverlib/sysctl.h"
#include "driverlib/uart.h"

/**
 * This is the mock file for the TIVAWARE uart.
 * This is limited to the functions currently in use for testing. 
 * If more functions in this library file are used as 
 * dependendencies, the corresponding mock declarations and 
 * definitions should be added.
 */

#define GPIO_PA0_U0RX           0x00000001
#define GPIO_PA1_U0TX           0x00000401

#define FFF_UART_FAKES_LIST(FUNC)     \
    FUNC(UARTConfigSetExpClk)       \
    FUNC(UARTFIFOEnable)       \
    FUNC(UARTEnable)       \
    FUNC(UARTCharPut)       \
    FUNC(UARTCharGet)        \
    FUNC(UARTCharsAvail)       

DECLARE_FAKE_VOID_FUNC(UARTConfigSetExpClk, uint32_t, uint32_t, uint32_t, uint32_t);
DECLARE_FAKE_VOID_FUNC(UARTFIFOEnable, uint32_t);
DECLARE_FAKE_VOID_FUNC(UARTEnable, uint32_t);
DECLARE_FAKE_VOID_FUNC(UARTCharPut, uint32_t, unsigned char);
DECLARE_FAKE_VALUE_FUNC(int32_t, UARTCharGet, uint32_t);
DECLARE_FAKE_VALUE_FUNC(bool, UARTCharsAvail, uint32_t);