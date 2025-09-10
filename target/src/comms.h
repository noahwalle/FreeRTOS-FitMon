/*********************************************************
 * comms.h - communications interface
 *
 * Created on: 23/03/2022
 * Author: Matt Suter
 *
 * Modified by Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
*********************************************************/

#ifndef COMMS_H
#define COMMS_H

#include <stdint.h>

#define MAX_COMMS_STR_LEN 32

void commsInit(void); // Init this library
void commsSend(const char *puc_buffer);
void commsReceive(char *puc_buffer, uint32_t size);
void commsJSON(char* receive_str, char* send_str);
void commsTask(void* args);
void processJSONCommand(char* command, char* response);

#endif /* COMMS_H */
