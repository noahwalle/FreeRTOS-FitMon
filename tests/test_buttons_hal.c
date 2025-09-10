/*
 * Buttons HAL Test Suite
 * Mark Day, Noah Walle, Nicholas Dewhurst
 * ENCE464 2025
 */

#include "buttons_HAL.h"

#include "unity.h"
#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/debug.h"
#include "inc/tm4c123gh6pm.h"

#include "tiva_mocks/sysctl_mock.h"
#include "tiva_mocks/gpio_mock.h"

//*****************************************************************************
// Constants
//*****************************************************************************
// UP button
#define UP_BUT_PERIPH  SYSCTL_PERIPH_GPIOE
#define UP_BUT_PORT_BASE  GPIO_PORTE_BASE
#define UP_BUT_PIN  GPIO_PIN_0
// DOWN button
#define DOWN_BUT_PERIPH  SYSCTL_PERIPH_GPIOD
#define DOWN_BUT_PORT_BASE  GPIO_PORTD_BASE
#define DOWN_BUT_PIN  GPIO_PIN_2
// LEFT button
#define LEFT_BUT_PERIPH  SYSCTL_PERIPH_GPIOF
#define LEFT_BUT_PORT_BASE  GPIO_PORTF_BASE
#define LEFT_BUT_PIN  GPIO_PIN_4
// RIGHT button
#define RIGHT_BUT_PERIPH  SYSCTL_PERIPH_GPIOF
#define RIGHT_BUT_PORT_BASE  GPIO_PORTF_BASE
#define RIGHT_BUT_PIN  GPIO_PIN_0

//*****************************************************************************
// Helper Functions
//*****************************************************************************
void setUp(void)
{
    buttonInitHAL();
}

void tearDown(void)
{
}

//*****************************************************************************
// Tests
//*****************************************************************************
void test_buttonInitHAL_initializes_up_button(void)
{
    TEST_ASSERT_EQUAL(UP_BUT_PERIPH, SysCtlPeripheralEnable_fake.arg0_history[0]);
    TEST_ASSERT_EQUAL(UP_BUT_PORT_BASE, GPIOPinTypeGPIOInput_fake.arg0_history[0]);
    TEST_ASSERT_EQUAL(UP_BUT_PIN, GPIOPinTypeGPIOInput_fake.arg1_history[0]);
    TEST_ASSERT_EQUAL(UP_BUT_PORT_BASE, GPIOPadConfigSet_fake.arg0_history[0]);
    TEST_ASSERT_EQUAL(UP_BUT_PIN, GPIOPadConfigSet_fake.arg1_history[0]);
    TEST_ASSERT_EQUAL(GPIO_STRENGTH_2MA, GPIOPadConfigSet_fake.arg2_history[0]);
    TEST_ASSERT_EQUAL(GPIO_PIN_TYPE_STD_WPD, GPIOPadConfigSet_fake.arg3_history[0]);
}

void test_buttonInitHAL_initializes_down_button(void)
{
    TEST_ASSERT_EQUAL_PTR(DOWN_BUT_PERIPH, SysCtlPeripheralEnable_fake.arg0_history[1]);
    TEST_ASSERT_EQUAL_PTR(DOWN_BUT_PORT_BASE, GPIOPinTypeGPIOInput_fake.arg0_history[1]);
    TEST_ASSERT_EQUAL_PTR(DOWN_BUT_PIN, GPIOPinTypeGPIOInput_fake.arg1_history[1]);
    TEST_ASSERT_EQUAL_PTR(DOWN_BUT_PORT_BASE, GPIOPadConfigSet_fake.arg0_history[1]);
    TEST_ASSERT_EQUAL_PTR(DOWN_BUT_PIN, GPIOPadConfigSet_fake.arg1_history[1]);
    TEST_ASSERT_EQUAL_PTR(GPIO_STRENGTH_2MA, GPIOPadConfigSet_fake.arg2_history[1]);
    TEST_ASSERT_EQUAL_PTR(GPIO_PIN_TYPE_STD_WPD, GPIOPadConfigSet_fake.arg3_history[1]);
}

void test_buttonInitHAL_initializes_left_button(void)
{
    TEST_ASSERT_EQUAL_PTR(LEFT_BUT_PERIPH, SysCtlPeripheralEnable_fake.arg0_history[2]);
    TEST_ASSERT_EQUAL_PTR(LEFT_BUT_PORT_BASE, GPIOPinTypeGPIOInput_fake.arg0_history[2]);
    TEST_ASSERT_EQUAL_PTR(LEFT_BUT_PIN, GPIOPinTypeGPIOInput_fake.arg1_history[2]);
    TEST_ASSERT_EQUAL_PTR(LEFT_BUT_PORT_BASE, GPIOPadConfigSet_fake.arg0_history[2]);
    TEST_ASSERT_EQUAL_PTR(LEFT_BUT_PIN, GPIOPadConfigSet_fake.arg1_history[2]);
    TEST_ASSERT_EQUAL_PTR(GPIO_STRENGTH_2MA, GPIOPadConfigSet_fake.arg2_history[2]);
    TEST_ASSERT_EQUAL_PTR(GPIO_PIN_TYPE_STD_WPU, GPIOPadConfigSet_fake.arg3_history[2]);
}

void test_buttonInitHAL_initializes_right_button(void)
{
    TEST_ASSERT_EQUAL_PTR(RIGHT_BUT_PERIPH, SysCtlPeripheralEnable_fake.arg0_history[3]);
    TEST_ASSERT_EQUAL_PTR(RIGHT_BUT_PORT_BASE, GPIOPinTypeGPIOInput_fake.arg0_history[3]);
    TEST_ASSERT_EQUAL_PTR(RIGHT_BUT_PIN, GPIOPinTypeGPIOInput_fake.arg1_history[3]);
    TEST_ASSERT_EQUAL_PTR(RIGHT_BUT_PORT_BASE, GPIOPadConfigSet_fake.arg0_history[3]);
    TEST_ASSERT_EQUAL_PTR(RIGHT_BUT_PIN, GPIOPadConfigSet_fake.arg1_history[3]);
    TEST_ASSERT_EQUAL_PTR(GPIO_STRENGTH_2MA, GPIOPadConfigSet_fake.arg2_history[3]);
    TEST_ASSERT_EQUAL_PTR(GPIO_PIN_TYPE_STD_WPU, GPIOPadConfigSet_fake.arg3_history[3]);
}

void test_buttonUpRead_returns_true_when_pin_high(void)
{
    GPIOPinRead_fake.return_val = UP_BUT_PIN;
    TEST_ASSERT_TRUE(buttonUpRead());
}

void test_buttonUpRead_returns_false_when_pin_low(void)
{
    GPIOPinRead_fake.return_val = 0;
    TEST_ASSERT_FALSE(buttonUpRead());
}

void test_buttonDownRead_returns_true_when_pin_high(void)
{
    GPIOPinRead_fake.return_val = DOWN_BUT_PIN;
    TEST_ASSERT_TRUE(buttonDownRead());
}

void test_buttonDownRead_returns_false_when_pin_low(void)
{
    GPIOPinRead_fake.return_val = 0;
    TEST_ASSERT_FALSE(buttonDownRead());
}

void test_buttonLeftRead_returns_true_when_pin_high(void)
{
    GPIOPinRead_fake.return_val = LEFT_BUT_PIN;
    TEST_ASSERT_TRUE(buttonLeftRead());
}

void test_buttonLeftRead_returns_false_when_pin_low(void)
{
    GPIOPinRead_fake.return_val = 0;
    TEST_ASSERT_FALSE(buttonLeftRead());
}

void test_buttonRightRead_returns_true_when_pin_high(void)
{
    GPIOPinRead_fake.return_val = RIGHT_BUT_PIN;
    TEST_ASSERT_TRUE(buttonRightRead());
}

void test_buttonRightRead_returns_false_when_pin_low(void)
{
    GPIOPinRead_fake.return_val = 0;
    TEST_ASSERT_FALSE(buttonRightRead());
}