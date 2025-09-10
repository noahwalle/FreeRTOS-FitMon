#include "average_mock.h"

DEFINE_FAKE_VALUE_FUNC(average_t*, averageInit, uint8_t);
DEFINE_FAKE_VOID_FUNC(averageWrite, average_t*, int32_t);
DEFINE_FAKE_VALUE_FUNC(int32_t, averageRead, average_t*);
DEFINE_FAKE_VALUE_FUNC(int32_t, averageGet, average_t*);
DEFINE_FAKE_VOID_FUNC(averageFree, average_t**);
DEFINE_FAKE_VALUE_FUNC(int, averageGetBufferSize, average_t*);