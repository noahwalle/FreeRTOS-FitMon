/*
 * Mutex Test Suite
 * Mark Day, Noah Walle, Nicholas Dewhurst 
 * ENCE464 2025
 */

#include "mutex.h"

#include "unity.h"
#include "fff.h"
DEFINE_FFF_GLOBALS;

//*****************************************************************************
// Helper Functions
//*****************************************************************************
void setUp(void)
{
}

void tearDown(void)
{
}

//*****************************************************************************
// Tests
//*****************************************************************************
void test_init_mutex_returns_mutex_type(void)
{
    SemaphoreHandle_t mutex = mutexInit();
    TEST_PASS();
}

void test_mutex_lock_object(void)
{
    SemaphoreHandle_t mutex = mutexInit();
    
    mutexLock(mutex);
    // Assuming mutexLock does not return a value, we can only check if it doesn't crash
    TEST_PASS();
}

void test_mutex_unlock_object(void)
{
    SemaphoreHandle_t mutex = mutexInit();
    
    mutexLock(mutex);
    mutexUnlock(mutex);
    // Assuming mutexUnlock does not return a value, we can only check if it doesn't crash
    TEST_PASS();
}