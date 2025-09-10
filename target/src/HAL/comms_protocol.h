/*
 * Comms Protocol HAL Tiva
 * Mark Day, Noah Walle, Nicholas Dewhurst
 * ENCE464 2025
 */

#ifndef COMMS_PROTOCOL_H
#define COMMS_PROTOCOL_H

#include <stdint.h>

void commsProtocolInit(void);
void commsProtocolSend(const char *puc_buffer);
void commsProtocolReceive(char *puc_buffer, uint32_t i);
void commsProtocolClear(void);
int commsProtocolAvailable(void);

#endif // COMMS_PROTOCOL_H