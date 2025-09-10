# ADR-6: Workout Logic

**Status**: Accepted

## Context

Currently everything to do with working out, steps taken, if it is a step, workout time and goal, are contained within module that deal with device level functionality such as managering acceleration so keeps step count.

It needs to be considered what is app layer for working out and what that module should contain. There is also another module just for workout goal, it needs to be decided if that will be absorbed in this new module or left as its own.

This desicion is is required as per the requirement to have a 3 layer architecture. 

## Decision

New module will contain all logic to do with steps, keeping step count, determining whether an acc is a step, etc. 
It will contain logic to keep track of timing the workout. determining start start and keeping track. it will absorb the goal module. this is for simplicity  


 