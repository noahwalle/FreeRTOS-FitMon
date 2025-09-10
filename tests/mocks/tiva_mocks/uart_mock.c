#include <stdint.h>
#include "uart_mock.h"

DEFINE_FAKE_VOID_FUNC(UARTConfigSetExpClk, uint32_t, uint32_t, uint32_t, uint32_t);
DEFINE_FAKE_VOID_FUNC(UARTFIFOEnable, uint32_t);
DEFINE_FAKE_VOID_FUNC(UARTEnable, uint32_t);
DEFINE_FAKE_VOID_FUNC(UARTCharPut, uint32_t, unsigned char);
DEFINE_FAKE_VALUE_FUNC(int32_t, UARTCharGet, uint32_t);
DEFINE_FAKE_VALUE_FUNC(bool, UARTCharsAvail, uint32_t);