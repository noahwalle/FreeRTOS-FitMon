/*
 * Switch HAL Test Suite
 * Mark Day, Noah Walle, Nicholas Dewhurst
 * ENCE464 2025
 */

#include "switch_HAL.h"

#include "unity.h"
#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "inc/hw_memmap.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"

#include "sysctl_mock.h"
#include "gpio_mock.h"

//*****************************************************************************
// Constant
//*****************************************************************************
#define SW1_PERIPH      SYSCTL_PERIPH_GPIOA
#define SW1_PORT_BASE   GPIO_PORTA_BASE
#define SW1_PIN         GPIO_PIN_7
#define SW1_NORMAL      false

//*****************************************************************************
// Helper Functions
//*****************************************************************************
void setUp(void)
{
    switchHALInit();
}

void tearDown(void)
{
}

//*****************************************************************************
// Tests
//*****************************************************************************
void test_switchHALInit_enables_peripheral(void)
{
    TEST_ASSERT_EQUAL(1, SysCtlPeripheralEnable_fake.call_count);
    TEST_ASSERT_EQUAL(SW1_PERIPH, SysCtlPeripheralEnable_fake.arg0_val);
}

void test_switchHALInit_sets_gpio_input(void)
{
    TEST_ASSERT_EQUAL(1, GPIOPinTypeGPIOInput_fake.call_count);
    TEST_ASSERT_EQUAL(SW1_PORT_BASE, GPIOPinTypeGPIOInput_fake.arg0_val);
    TEST_ASSERT_EQUAL(SW1_PIN, GPIOPinTypeGPIOInput_fake.arg1_val);
}

void test_switchHALInit_configures_pad(void)
{
    TEST_ASSERT_EQUAL(1, GPIOPadConfigSet_fake.call_count);
    TEST_ASSERT_EQUAL(SW1_PORT_BASE, GPIOPadConfigSet_fake.arg0_val);
    TEST_ASSERT_EQUAL(SW1_PIN, GPIOPadConfigSet_fake.arg1_val);
    TEST_ASSERT_EQUAL(GPIO_STRENGTH_2MA, GPIOPadConfigSet_fake.arg2_val);
    TEST_ASSERT_EQUAL(GPIO_PIN_TYPE_STD_WPD, GPIOPadConfigSet_fake.arg3_val);
}

void test_switchHALValue_returns_true_when_pin_high(void)
{
    GPIOPinRead_fake.return_val = SW1_PIN;
    TEST_ASSERT_TRUE(switchHALValue());
}

void test_switchHALValue_returns_false_when_pin_low(void)
{
    GPIOPinRead_fake.return_val = 0;
    TEST_ASSERT_FALSE(switchHALValue());
}