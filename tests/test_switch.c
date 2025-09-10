/*
 * Switch Test Suite
 * Mark Day, Noah Walle, Nicholas Dewhurst
 * ENCE464 2025
 */

#include "switch.h"

#include "unity.h"
#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "switch_HAL_mock.h"

//*****************************************************************************
// Constant
//*****************************************************************************
#define NUM_SW_POLLS 3

//*****************************************************************************
// Helper Functions
//*****************************************************************************
void setUp(void)
{
    // Ensure clean state before each test
    switchHALInit_fake.call_count = 0;
    switchHALValue_fake.call_count = 0;
    switchHALValue_fake.return_val = SW1_NORMAL;
    switchInit();
}

void tearDown(void)
{
}

//*****************************************************************************
// Tests
//*****************************************************************************
void test_switchInit_calls_HALInit_and_sets_initial_state(void)
{
    // switchInit called in setUp
    TEST_ASSERT_EQUAL(1, switchHALInit_fake.call_count);
    TEST_ASSERT_EQUAL(SW1_NORMAL, switchIsUp());
    TEST_ASSERT_EQUAL(0, switchReturnCount());
    TEST_ASSERT_FALSE(switchReturnFlag());
}

void test_switchUpdate_no_change_resets_count(void)
{
    switchHALValue_fake.return_val = false;
    switchUpdate();
    TEST_ASSERT_EQUAL(0, switchReturnCount());
    TEST_ASSERT_FALSE(switchReturnFlag());
}

void test_switchUpdate_detects_state_change_after_polls(void)
{
    switchHALValue_fake.return_val = true;
    for (int i = 0; i < NUM_SW_POLLS; i++) {
        switchUpdate();
    }
    TEST_ASSERT_EQUAL(true, switchIsUp());
    TEST_ASSERT_EQUAL(0, switchReturnCount());
    TEST_ASSERT_TRUE(switchReturnFlag());
}

void test_switchUpdate_increments_count_on_change_below_threshold(void)
{
    switchHALValue_fake.return_val = true;
    switchUpdate();
    TEST_ASSERT_EQUAL(1, switchReturnCount());
    TEST_ASSERT_FALSE(switchReturnFlag());
    TEST_ASSERT_EQUAL(false, switchIsUp());
}

void test_switchIsUp_returns_current_state(void)
{
    switchHALValue_fake.return_val = true;
    for (int i = 0; i < NUM_SW_POLLS; i++) {
        switchUpdate();
    }
    TEST_ASSERT(switchIsUp());
    switchHALValue_fake.return_val = false;
    for (int i = 0; i < NUM_SW_POLLS; i++) {
        switchUpdate();
    };
    TEST_ASSERT_FALSE(switchIsUp());
}

