#include "fff.h"
#include "average.h"

/**
 * This is a macro that allows us to perform
 * an operation on all the functions declared
 * in this mock at once for shorthand. The most
 * obvious use for this is reseting the fake 
 * objects all together in the setUp function.
 */
#define FFF_AVERAGE_FAKES_LIST(FUNC) \
    FUNC(averageInit)               \
    FUNC(averageWrite)          \
    FUNC(averageRead)          \
    FUNC(averageGet)                \
    FUNC(averageFree)           \
    FUNC(averageGetBufferSize)           \


DECLARE_FAKE_VALUE_FUNC(average_t*, averageInit, uint8_t);
DECLARE_FAKE_VOID_FUNC(averageWrite, average_t*, int32_t);
DECLARE_FAKE_VALUE_FUNC(int32_t, averageRead, average_t*);
DECLARE_FAKE_VALUE_FUNC(int32_t, averageGet, average_t*);
DECLARE_FAKE_VOID_FUNC(averageFree, average_t**);
DECLARE_FAKE_VALUE_FUNC(int, averageGetBufferSize, average_t*);
