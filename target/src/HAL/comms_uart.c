/*
 * Comms Protocol HAL Header
 * Mark Day, Noah Walle, Nicholas Dewhurst
 * ENCE464 2025
 */

#include "comms_protocol.h"

#include <stdbool.h>

#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_ints.h"
#include "driverlib/gpio.h"
#include "driverlib/uart.h"
#include "driverlib/sysctl.h"
#include "driverlib/systick.h"
#include "driverlib/debug.h"
#include "driverlib/pin_map.h"
#include "utils/ustdlib.h"

//*****************************************************************************
// Constants
//*****************************************************************************
#define PART_TM4C1230C3PM
#define gcc

#define GPIO_PA0_U0RX           0x00000001
#define GPIO_PA1_U0TX           0x00000401

#define BAUD_RATE 9600
#define UART_USB_BASE           UART0_BASE
#define UART_USB_PERIPH_UART    SYSCTL_PERIPH_UART0
#define UART_USB_PERIPH_GPIO    SYSCTL_PERIPH_GPIOA
#define UART_USB_GPIO_BASE      GPIO_PORTA_BASE
#define UART_USB_GPIO_PIN_RX    GPIO_PIN_0
#define UART_USB_GPIO_PIN_TX    GPIO_PIN_1
#define UART_USB_GPIO_PINS      UART_USB_GPIO_PIN_RX | UART_USB_GPIO_PIN_TX

//*****************************************************************************
// Functions
//*****************************************************************************
void commsProtocolInit(void)
{
    SysCtlPeripheralEnable(UART_USB_PERIPH_UART);
    SysCtlPeripheralEnable(UART_USB_PERIPH_GPIO);

    GPIOPinTypeUART(UART_USB_GPIO_BASE, UART_USB_GPIO_PINS);
    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);

    UARTConfigSetExpClk(UART_USB_BASE, SysCtlClockGet(), BAUD_RATE,
            UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE |
            UART_CONFIG_PAR_NONE);
    UARTFIFOEnable(UART_USB_BASE);
    UARTEnable(UART_USB_BASE);
}

void commsProtocolSend(const char *puc_buffer)
{
    UARTCharPut(UART_USB_BASE, *puc_buffer);
}

void commsProtocolReceive(char *puc_buffer, uint32_t i)
{
    puc_buffer[i] = UARTCharGet(UART_USB_BASE);
}

void commsProtocolClear(void)
{
    while (UARTCharsAvail(UART_USB_BASE))
    {
        UARTCharGet(UART_USB_BASE); 
    }
}

int commsProtocolAvailable(void)
{
    return UARTCharsAvail(UART_USB_BASE);
}
