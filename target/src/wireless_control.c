/**********************************************************
 * wireless_control.c - commands for the wireless communication
 * interfaces
 *
 * Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
 *********************************************************/

#include "wireless_control.h"

#include <stdio.h>

#include "display_manager.h"
#include "accl_manager.h"
#include "input_manager.h"
#include "workout.h"

void writeJSONObject(char* response)
{
    int stepCount = workoutGetStepsTaken();
    int distanceTravelled = (workoutGetStepsTaken() * 9 + 5) / 10;
    int stepGoal = workoutGoalGetCurrent();
    const char* stepUnit = (displayGetMode() == DISPLAY_STEPS) ? "Steps" :
                           (displayGetMode() == DISPLAY_GOAL) ? "Metres" : "Set Goal";
    const char* distanceUnit = (displayGetUnits() == DISPLAY_UNITS_SI) ? "steps/km" : "percent/mi";
    const char* currentScreen = (displayGetMode() == DISPLAY_STEPS) ? "Steps" :
                                (displayGetMode() == DISPLAY_DISTANCE) ? "Metres" : "Set Goal";
    const char* currentMode = getDebugMode() ? "Test" : "User";
    uint32_t timeSinceReset = workoutGetElapsedTime();

    snprintf(response, JSON_RESPONSE_BUFFER_SIZE, "{ \"status\" :\"ok\", \"steps\" :%d,"
             "\"dist\" :%d, \"goal\" :%d, \"stepUnit\" :\"%s\","
             "\"distanceUnit\" :\"%s\", \"currentScreen\" :\"%s\","
             "\"currentMode\" :\"%s\", \"timeSinceReset\" :%lu}\n",
             stepCount, distanceTravelled, stepGoal, stepUnit, distanceUnit,
             currentScreen, currentMode, timeSinceReset);
}

void cmdget(char *response)
{
    writeJSONObject(response);
}

void cmdToggleDebugMode(char *response)
{
    setSwitchStatus(!getSwitchStatus());
    setDebugMode(!getDebugMode());
    writeJSONObject(response);
}

void cmdToggleDisplaySteps(char *response)
{
    (displayGetMode() == DISPLAY_STEPS) ? displaySetMode(DISPLAY_DISTANCE) : displaySetMode(DISPLAY_STEPS);
    writeJSONObject(response);
}

void cmdToggleUnits(char *response)
{
    (displayGetUnits() == DISPLAY_UNITS_SI) ? displaySetUnits(DISPLAY_UNITS_ALTERNATE) : displaySetUnits(DISPLAY_UNITS_SI);
    writeJSONObject(response);
}

void cmdSetGoal(char *response, uint32_t goal)
{
    workoutGoalSetCurrent(goal);
    writeJSONObject(response);
}

void cmdToggleDisplayGoal(char *response)
{
    (displayGetMode() == DISPLAY_STEPS) ? displaySetMode(DISPLAY_GOAL) : displaySetMode(DISPLAY_STEPS);
    writeJSONObject(response);
}

void cmdReset(char *response)
{
    workoutReset();
    writeJSONObject(response);
}

void cmdSetStepCount(char *response, uint32_t step_count)
{
    workoutSetStepsTaken(step_count);
    writeJSONObject(response);
}

// Assume SI
void cmdSetDistance(char *response, uint32_t distance)
{
    workoutSetStepsTaken(distance * 10 / 9);
    writeJSONObject(response);
}