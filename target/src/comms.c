/*********************************************************
 * comms.c - Sends comma-separated values over comms
 *
 * Created on: 23/03/2022
 * Author: Matt Suter
 *
 * Modified by Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
 *********************************************************/

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "comms.h"
#include "HAL/comms_protocol.h"
#include "wireless_control.h"
#include "input_manager.h"

#include "FreeRTOS.h"
#include "task.h"

//********************************************************
// Constants and static vars
//********************************************************
#define RATE_SYSTICK_HZ 1000
#define RATE_SERIAL_PLOT_HZ 100

/*******************************************
 *      Global functions
 *******************************************/
void commsInit(void)
{
    commsProtocolInit();
}

void commsSend(const char* puc_buffer)
{
    while (*puc_buffer) {
        commsProtocolSend(puc_buffer);
        puc_buffer++;
    }
}

void commsReceive(char* puc_buffer, uint32_t max_size)
{
    uint32_t i = 0;
    while ((i < max_size - 1 )) {
        if (commsProtocolAvailable()) {
            commsProtocolReceive(puc_buffer, i);
            i++;

            if (i >= 2 && puc_buffer[i - 2] == '>' && puc_buffer[i - 1] == ' ') {
                i -= 2;
                puc_buffer[i] = '\0';
                break;
            }
        }
    }
}

void commsJSON(char* receive_str, char* send_str)
{
    commsProtocolClear();
    commsReceive(receive_str, MAX_COMMS_STR_LEN);
    processJSONCommand(receive_str, send_str);
    commsSend(send_str);
}

void commsTask(void *args)
{
    static char send_str[JSON_RESPONSE_BUFFER_SIZE];
    static char receive_str[JSON_RESPONSE_BUFFER_SIZE];

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(RATE_SYSTICK_HZ / RATE_SERIAL_PLOT_HZ));
        commsJSON(receive_str, send_str);
    }
}

void processJSONCommand(char* command, char* response)
{
    if (strcmp(command, "fm!get") == 0) {
        cmdget(response);
    } else if (strcmp(command, "fm!toggleDebugMode") == 0) {
        cmdToggleDebugMode(response);
    } else if (strcmp(command, "fm!toggleDisplaySteps") == 0) {
        cmdToggleDisplaySteps(response);
    } else if (strcmp(command, "fm!toggleUnits") == 0) {
        cmdToggleUnits(response);
    } else if (strncmp(command, "fm!setGoal ", 10) == 0) {
        char* goal = command + 10;
        uint32_t goalvalue = atoi(goal);
        cmdSetGoal(response, goalvalue);
    } else if (strcmp(command, "fm!toggleDisplayGoal") == 0) {
        cmdToggleDisplayGoal(response);
    } else if (strcmp(command, "fm!reset") == 0) {
        cmdReset(response);
    } else if (strncmp(command, "fm!setStepCount ", 15) == 0) {
        if (getDebugMode()) {
            char* step_count_str = command + 15;
            uint32_t step_count = atoi(step_count_str);
            cmdSetStepCount(response, step_count);
        } else {
            snprintf(response, JSON_RESPONSE_BUFFER_SIZE, "{\"status\" :\"error\",\"message\" :\"NOT IN DEBUG MODE\"}\n");
        }
    } else if (strncmp(command, "fm!setDistance ", 14) == 0) {
        if (getDebugMode()) {
            char* distance_str = command + 14;
            uint32_t distance = atoi(distance_str);
            cmdSetDistance(response, distance);
        } else {
            snprintf(response, JSON_RESPONSE_BUFFER_SIZE, "{\"status\" :\"error\",\"message\" :\"NOT IN DEBUG MODE\"}\n");
        }
    } else {
        snprintf(response, JSON_RESPONSE_BUFFER_SIZE, "{\"status\" :\"error\",\"message\" :\"Unknown command: %s\"}\n", command);
    }
}