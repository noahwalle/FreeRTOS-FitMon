/**********************************************************
 * workout.h - header for application logic
 *
 * Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
 *********************************************************/

#ifndef WORKOUT_H
#define WORKOUT_H
 
#include "accl_manager.h" 
#include <stdint.h> 
#include <stdbool.h>

void workoutInit(void);
void workoutTask(void* arg);
void workoutGoalReachedTask(void* arg);

void workoutSetStepsTaken(uint32_t steps); 
uint32_t workoutGetStepsTaken(void);
void workoutIsStep(vector3_t acc, bool* step_high);

void workoutSetStartTime(unsigned long time);       // for manual time variable setting
unsigned long workoutGetStartTime(void);            // returns time variable
void workoutStartTime(void);                        // sets time = 0 on reset
void workoutTime(void);                             // calculates and assigns time to workout_time variables
unsigned long workoutGetElapsedTime(void);          // returns workout_time variable
void workoutReset(void);                            // resets time, steps, and goal

void workoutGoalInit(void);
uint32_t workoutGoalGetNew(void); // returns potentiometer reading converted to valid steps value
void workoutGoalUpdateTask(void *args); //runs periodicaly, sets new goal according to potentiometer
uint32_t workoutGoalGetCurrent(void);
void workoutGoalSetCurrent(uint32_t goal);
void workoutGoalPollTask(void *args);
void workoutGoalUpdateNew(void); // public so goalUpdateTask can be tested indirectly
void workoutGoalReached(void);

#endif // WORKOUT_H