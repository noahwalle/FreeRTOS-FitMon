/*
 * Wireless Test Suite
 * Mark Day, Noah Walle, Nicholas Dewhurst
 * ENCE464 2025
 */

#include "wireless_control.h"

#include "unity.h"
#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "comms.h"
#include "tiva_mocks/sysctl_mock.h"
#include "tiva_mocks/uart_mock.h"
#include "display_manager_mock.h"
#include "input_manager_mock.h"
#include "accl_manager_mock.h"
#include "comms_protocol_mock.h"
#include "workout_mock.h"

#include <string.h>

//*****************************************************************************
// Global variables
//*****************************************************************************
char response[256];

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
// tests
//*****************************************************************************
void test_cmdToggleDebugMode_given_initial_state_when_toggled_then_debug_mode_flips(void)
{
    // Given
    getSwitchStatus_fake.return_val = 0;
    getDebugMode_fake.return_val = 0;

    // When
    cmdToggleDebugMode(response);

    // Then
    TEST_ASSERT_EQUAL(1, setSwitchStatus_fake.arg0_val);
    TEST_ASSERT_EQUAL(1, setDebugMode_fake.arg0_val);
}

void test_cmdToggleDisplaySteps_given_display_mode_steps_when_toggled_then_switch_to_distance(void)
{
    // Given
    displayGetMode_fake.return_val = DISPLAY_STEPS;

    // When
    cmdToggleDisplaySteps(response);

    // Then
    TEST_ASSERT_EQUAL(3, displayGetMode_fake.call_count);
    TEST_ASSERT_EQUAL(1, displaySetMode_fake.call_count);
}

void test_cmdToggleDisplaySteps_given_display_mode_distance_when_toggled_then_switch_to_steps(void)
{
    // Given
    displayGetMode_fake.return_val = DISPLAY_DISTANCE;

    // When
    cmdToggleDisplaySteps(response);

    // Then
    TEST_ASSERT_EQUAL(5, displayGetMode_fake.call_count);
}

void test_cmdSetGoal_given_new_goal_when_set_then_goal_is_updated(void)
{
    // Given
    uint32_t new_goal = 1000;

    // When
    cmdSetGoal(response, new_goal);

    // Then
    TEST_ASSERT_EQUAL(1, workoutGoalSetCurrent_fake.call_count);
    TEST_ASSERT_EQUAL(new_goal, workoutGoalSetCurrent_fake.arg0_val);
}

void test_cmdReset_given_non_zero_state_when_reset_then_values_are_zeroed(void)
{
    // When
    cmdReset(response);

    // Then
    TEST_ASSERT_EQUAL(1, workoutReset_fake.call_count);
}

void test_cmdSetStepCount_given_new_step_count_when_set_then_steps_are_updated(void)
{
    // Given
    uint32_t new_step_count = 500;

    // When
    cmdSetStepCount(response, new_step_count);

    // Then
    TEST_ASSERT_EQUAL(1, workoutSetStepsTaken_fake.call_count);
    TEST_ASSERT_EQUAL(new_step_count, workoutSetStepsTaken_fake.arg0_val);
}

void test_cmdSetDistance_given_new_distance_when_set_then_steps_are_calculated(void)
{
    // Given
    uint32_t new_distance = 100;

    // When
    cmdSetDistance(response, new_distance);

    // Then
    TEST_ASSERT_EQUAL(1, workoutSetStepsTaken_fake.call_count);
    TEST_ASSERT_EQUAL(new_distance * 10 / 9, workoutSetStepsTaken_fake.arg0_val);
}