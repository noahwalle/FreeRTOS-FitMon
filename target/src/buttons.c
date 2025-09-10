// *******************************************************
// 
// buttons4.c
//
// Support for a set of FOUR specific buttons on the Tiva/Orbit.
// ENCE361 sample code.
// The buttons are:  UP and DOWN (on the Orbit daughterboard) plus
// LEFT and RIGHT on the Tiva.
//
// Note that pin PF0 (the pin for the RIGHT pushbutton - SW2 on
//  the Tiva board) needs special treatment - See PhilsNotesOnTiva.rtf.
//
// P.J. Bones UCECE
// Modified by Mark Day, Nicholas Dewhurst, Noah Walle
// ENCE464 2025
// 
// *******************************************************
#include "buttons.h"

#include <stdint.h>
#include <stdbool.h>

#include "HAL\buttons_HAL.h"

// *******************************************************
// Global constants
// *******************************************************
static bool but_state[NUM_BUTS];	// Corresponds to the electrical state
static uint8_t but_count[NUM_BUTS];
static bool but_flag[NUM_BUTS];
static bool but_normal[NUM_BUTS];   // Corresponds to the electrical state

void buttonsInit(void)
{
    buttonInitHAL();
	int i;
    but_normal[UP] = UP_BUT_NORMAL;
    but_normal[DOWN] = DOWN_BUT_NORMAL;
    but_normal[LEFT] = LEFT_BUT_NORMAL;
    but_normal[RIGHT] = RIGHT_BUT_NORMAL;

	for (i = 0; i < NUM_BUTS; i++)
	{
		but_state[i] = but_normal[i];
		but_count[i] = 0;
		but_flag[i] = false;
	}
}

// *******************************************************
// updateButtons: Function designed to be called regularly. It polls all
// buttons once and updates variables associated with the buttons if
// necessary.  It is efficient enough to be part of an ISR, e.g. from
// a SysTick interrupt.
// Debounce algorithm: A state machine is associated with each button.
// A state change occurs only after NUM_BUT_POLLS consecutive polls have
// read the pin in the opposite condition, before the state changes and
// a flag is set.  Set NUM_BUT_POLLS according to the polling rate.
void buttonsUpdate(void)
{
	bool but_value[NUM_BUTS];
	int i;
	
	// Read the pins; true means HIGH, false means LOW
	but_value[UP] = buttonUpRead();
	but_value[DOWN] = buttonDownRead();
    but_value[LEFT] = buttonLeftRead();
    but_value[RIGHT] = buttonRightRead();
	// Iterate through the buttons, updating button variables as required
	for (i = 0; i < NUM_BUTS; i++)
	{
        if (but_value[i] != but_state[i])
        {
        	but_count[i]++;
        	if (but_count[i] >= NUM_BUT_POLLS)
        	{
        		but_state[i] = but_value[i];
        		but_flag[i] = true;	   // Reset by call to checkButton()
        		but_count[i] = 0;
        	}
        }
        else
        	but_count[i] = 0;
	}
}

// *******************************************************
// checkButton: Function returns the new button logical state if the button
// logical state (PUSHED or RELEASED) has changed since the last call,
// otherwise returns NO_CHANGE.
uint8_t buttonCheck(uint8_t but_name)
{
	if (but_flag[but_name])
	{
		but_flag[but_name] = false;
		if (but_state[but_name] == but_normal[but_name])
			return RELEASED;
		else
			return PUSHED;
	}
	return NO_CHANGE;
}

// Function which returns current button state. Abstracts GPIO function calls for other modules
bool isDown(uint8_t but_name) {
    return but_state[but_name];
}
