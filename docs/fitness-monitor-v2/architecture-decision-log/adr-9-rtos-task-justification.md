# ADR-9: Justification for RTOS Tasks

**Status**: Accepted

## Context
There are 13 RTOS tasks which is a lot. How can we justify this many tasks?

## Decision
With the program's three-layer architecture it makes sense to have small polling tasks at the lowest level that poll the hardware. These are called relatively frequently. The device and application logic tasks are event-driven in the event that the state of the inputs changes. So this frees up CPU in the main loop to not continuously have to update logic and devices when they are not actually subject to change.

The alternative to a high task count is to do less tasks. For example, hardware tasks could be all placed into 1 task, all the device tasks into a task, etc. This would use less memory but more CPU utilisation and may have a longer hang time. 

## Consequences

The drawback is that a lot of tasks share priority 3 which makes that priority have a potential high hang time equal to combined time of all those priority tasks. However, we use much less CPU at the expense of memory.
