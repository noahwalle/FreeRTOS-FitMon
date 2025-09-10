#include "fff.h"
#include "comms_protocol.h"

/**
 * This is a macro that allows us to perform
 * an operation on all the functions declared
 * in this mock at once for shorthand. The most
 * obvious use for this is reseting the fake 
 * objects all together in the setUp function.
 */
#define FFF_COMMS_PROTOCOL_FAKES_LIST(FUNC) \
    FUNC(commsProtocolInit)               \
    FUNC(commsProtocolSend)          \
    FUNC(commsProtocolReceive)                \
    FUNC(commsProtocolClear)                 \
    FUNC(commsProtocolAvailable)

DECLARE_FAKE_VOID_FUNC(commsProtocolInit);
DECLARE_FAKE_VOID_FUNC(commsProtocolSend, const char*);
DECLARE_FAKE_VOID_FUNC(commsProtocolReceive, char*, uint32_t);
DECLARE_FAKE_VOID_FUNC(commsProtocolClear);
DECLARE_FAKE_VALUE_FUNC(int, commsProtocolAvailable);