#include "comms_protocol_mock.h"

DEFINE_FAKE_VOID_FUNC(commsProtocolInit);
DEFINE_FAKE_VOID_FUNC(commsProtocolSend, const char*);
DEFINE_FAKE_VOID_FUNC(commsProtocolReceive, char*, uint32_t);
DEFINE_FAKE_VOID_FUNC(commsProtocolClear);
DEFINE_FAKE_VALUE_FUNC(int, commsProtocolAvailable);