# ADR-4: Usage of SemaphoreHandle_t

**Status**: Accepted 

## Context
The mutex module makes wrapper functions for all of the
relevant functions in <semphr.h>. The question is why
is the SemaphoreHandle_t not abstracted the same way.

## Decision
The point of leaving the SemaphoreHandle_t as is and not
creating a new mutexHandle_t or something equivalent is because
it would involve allocating memory for the mutex handle, and
also calling the function xSemaphoreCreate, which seems
like an unecessary amount of abstraction.

## Consequences
The only drawback is the users will have all of the intuitive
mutex function names, but not the intuitive mutex type.

ie
SemaphoreHandle_t;
mutexInit();
mutexLock();
mutexUnlock();

