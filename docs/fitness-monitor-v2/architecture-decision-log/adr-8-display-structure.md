# ADR-8: display_manager Structure

**Status**: Accepted

## Context
display_manager directly depends on the OrbitOLED module. This prohibits the program from being portable to diffrent hardware. In adition, the module performs many diffrent tasks such as calculating values relating to the workout and keeping track of time.

## Decision

Adopt a three layered structure for the display manager, by moving calls to the OrbitOLED module into a Hardware abstraction layer, and moving workout logic into a logic layer above the module.
 
