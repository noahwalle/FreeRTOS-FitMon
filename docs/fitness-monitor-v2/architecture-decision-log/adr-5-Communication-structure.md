# ADR-5: Communication structure

**Status**: Accepted  

## Context
comms.c is a large file with a lot of functions. These functions cover everything to do with the uart interface and processing commands from the uart. This means that the file has multiple functionality and is very confusing to understand. it also does not fit into three-layered architecture. 

The key considerations is how to seperate the file into what subfiles and how will thoses sub files interact. 

As per specs, there will need to be a HAL, Device and App layers

## Decision

The device will be broken into 3 layers 

|Name       |discription    | level |
|---|---|---|
|wireless_control.c| Contains all functions that relate to processing commmands from the serial. it will also interface with the rest of the code base such as changing step values, changing screens, etc. It also produces the JSON object response.It decides what command to be called| App layer|
|Comms.c|This module is incharge of receiving and sending strings. It contains RTOS tasks that acheieve this by calling appropiate functions from the protocol. it unsures strs are correct in structure, ie adds null type deals with termination|Device layer|
|comms_uart.c| Deals with the protocol and hardware for the comms module. so it does both abstracting what type of interface being used bluetooth, wifi, serial, etc and abstracts the hardware from comms.| Hardware Layer|

## Consequences

There is a double functionality in comms_uart where it does both hardware and protocol abstraction but this is justified as any changes in protocol will require changes in hardware calls. Therefore there is no benefit gain from in having a hardware layer which would be a one for one wrapper. 