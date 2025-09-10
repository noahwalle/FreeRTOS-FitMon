# ADR-3: switches -> switch renaming convention

**Status**: Accepted 

## Context
Module containing a singular switch has name switcthes. This had led to function names being called both switch** and switches**. Which is confusing.
Need to decide switch or switches can not be both.   

## Decision

switch is the obvious option as there is only one switch.

switches.c -> switch.c
switches.h -> switch.h

switches_hal_TIVA.c -> switch_hal_TIVA.c
switches_hal.h      -> switch_hal.h

## Consequences

Time to go through modules and change names.

 