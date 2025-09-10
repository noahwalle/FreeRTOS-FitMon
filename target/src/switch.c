/**********************************************************
 * switch.c - read values from a toggle switch
 * Created 21/4/22
 * Author: Daniel Rabbidge
 * Based on the structure of buttons4.c by P.J Bones
 *
 * Modified by Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
 *********************************************************/

 #include "switch.h"
#include "HAL/switch_HAL.h"

#include <stdint.h>

#define NUM_SW_POLLS 3

// *******************************************************
// Globals to module
// *******************************************************
static bool SW_state;	// Corresponds to the electrical state
static uint8_t SW_count;
static bool SW_flag;

// *******************************************************
void switchInit(void)
{
	switchHALInit();

    SW_state = SW1_NORMAL;
    SW_count = 0;
    SW_flag = false;
}

// *******************************************************
// updateSwitch: Function designed to be called regularly. It polls the switch and changes its state with debouncing
// Debounce algorithm: A state machine is associated with each button.
// A state change occurs only after NUM_SW_POLLS consecutive polls have
// read the pin in the opposite condition, before the state changes and
// a flag is set.  Set NUM_SW_POLLS according to the polling rate.
void switchUpdate(void)
{
    bool SW_value;

    // Read the pins; true means HIGH, false means LOW
    SW_value = switchHALValue();

    if (SW_value != SW_state)
    {
        SW_count++;
        if (SW_count >= NUM_SW_POLLS)
        {
            SW_state = SW_value;
            SW_flag = true;    // Reset by call to checkButton()
            SW_count = 0;
        }
    }
    else
        SW_count = 0;
}

// A function that returns the switch state in order to abstract GPIO functions in other modules
bool switchIsUp(void)
{
    return SW_state;
}

uint8_t switchReturnCount(void)
{
    return SW_count;
}

bool switchReturnFlag(void)
{
    return SW_flag;
}