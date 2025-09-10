/**********************************************************
 * wireless_control.h - header for wireless command interface
 *
 * Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
 *********************************************************/

#ifndef WIRELESS_CONTROL_H
#define WIRELESS_CONTROL_H

#include <stdint.h>

#define JSON_RESPONSE_BUFFER_SIZE 256


void writeJSONObject(char* response);
void cmdget(char* response);
void cmdToggleDebugMode(char* response);
void cmdToggleDisplaySteps(char* response);
void cmdToggleUnits(char* response);
void cmdSetGoal(char* response, uint32_t goal);
void cmdToggleDisplayGoal(char* response);
void cmdReset(char* response);
void cmdSetStepCount(char* response, uint32_t step_count);
void cmdSetDistance(char* response, uint32_t distance);

#endif