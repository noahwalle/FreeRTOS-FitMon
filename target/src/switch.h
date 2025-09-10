/**********************************************************
// switch.h - header file for switch module
// Daniel Rabbidge
//
// Modified by Mark Day, Nicholas Dewhurst, Noah Walle
// ENCE464 2025
*********************************************************/
#ifndef SWITCHES_H_
#define SWITCHES_H_

#include <stdint.h>
#include <stdbool.h>

// *******************************************************
// initSwitch: Initialise the variables associated with the switch
// defined by the constants above.
void switchInit(void);


// *******************************************************
// updateSwitch: Function designed to be called regularly. It polls the switch
// and updates variables associated with the switch if
// necessary.
void switchUpdate(void);


// *******************************************************
// Function that returns the state of the switch. Used to abstract GPIO function calls in other modules
bool switchIsUp(void);

uint8_t switchReturnCount(void);

bool switchReturnFlag(void);

#endif /*SWITCHES_H_*/
