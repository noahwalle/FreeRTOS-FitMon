/*
 * Workout Test Suite
 * Mark Day, Noah Walle, Nicholas Dewhurst
 * ENCE464 2025
 */

#include "workout.h"

#include "unity.h"
#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "FreeRTOS_mock.h"
#include "ADC_read_mock.h"
#include "accl_manager_mock.h"
#include "display_manager_mock.h"

//*****************************************************************************
// Constants
//*****************************************************************************
#define STEP_THRESHOLD_HIGH 270
#define STEP_THRESHOLD_LOW 235

#define STEP_MIN_GOAL 100
#define MAX_POT_VALUE 4095
#define MAX_GOAL 20000
#define STEP_GOAL_ROUNDING 100
#define TARGET_DISTANCE_DEFAULT 1000

#define STEPS_TEST 300 
#define MAX_STEPS_TEST 20000

//*****************************************************************************
// Global Variables
//*****************************************************************************
QueueHandle_t accel_queue;

//*****************************************************************************
// Helper Functions
//*****************************************************************************
void reset_fff(void)
{
    FFF_FREERTOS_MOCK_LIST(RESET_FAKE);
    FFF_ADC_READ_MOCK_LIST(RESET_FAKE);
    FFF_RESET_HISTORY();
}

void setUp(void) {
    workoutInit();
    reset_fff();
}

void tearDown(void) {
    // Clean up if necessary
}

void test_empty_test(void) {
    // This is an empty test to ensure the test framework is working
    TEST_PASS();
}

//*****************************************************************************
// Tests
//*****************************************************************************
void test_given_steps_taken_should_return_correct_value(void) {
    uint32_t steps = 10;
    workoutSetStepsTaken(steps);
    TEST_ASSERT_EQUAL(steps, workoutGetStepsTaken());
}

void test_givenWorkoutInitialized_thenStepsShouldStartAtZero(void) {
    // Ensure the step count starts at zero
    TEST_ASSERT_EQUAL(0, workoutGetStepsTaken());
}

void test_givenHighAcceleration_thenSingleStepShouldBeDetected(void) {
    vector3_t acc_high = { .x = 200, .y = 200, .z = 200 }; // Combined > STEP_THRESHOLD_HIGH
    bool step_high = false;

    // Simulate a high acceleration to trigger a step
    workoutIsStep(acc_high, &step_high);
    TEST_ASSERT_TRUE(step_high);
    TEST_ASSERT_EQUAL(1, workoutGetStepsTaken());
}

void test_givenMultipleHighAccelerations_thenMultipleStepsShouldBeDetected(void) {
    vector3_t acc_high = { .x = 200, .y = 200, .z = 200 }; // Combined > STEP_THRESHOLD_HIGH
    vector3_t acc_low = { .x = 100, .y = 100, .z = 100 };  // Combined < STEP_THRESHOLD_LOW
    bool step_high = false;

    // Simulate multiple steps
    for (int i = 0; i < 5; i++) {
        workoutIsStep(acc_high, &step_high);
        workoutIsStep(acc_low, &step_high);
    }

    TEST_ASSERT_EQUAL(5, workoutGetStepsTaken());
}

void test_givenLowAcceleration_thenNoStepsShouldBeDetected(void) {
    vector3_t acc_low = { .x = 100, .y = 100, .z = 100 };  // Combined < STEP_THRESHOLD_LOW
    bool step_high = false;
    
    // Simulate low acceleration (no step)
    workoutIsStep(acc_low, &step_high);
    TEST_ASSERT_FALSE(step_high);
    TEST_ASSERT_EQUAL(0, workoutGetStepsTaken());
}

void test_givenWorkoutStartTickSet_thenStartTickShouldBeSetCorrectly(void) {
    unsigned long expected_tick = 12345;

    // Test the set function
    workoutSetStartTime(expected_tick);

    // Verify that the internal state is updated (indirectly through get)
    unsigned long actual_tick = workoutGetStartTime();
    TEST_ASSERT_EQUAL(expected_tick, actual_tick);
}

void test_givenWorkoutStartTickGet_thenDefaultValueShouldBeZero(void) {
    // Test the get function without setting a value
    unsigned long actual_tick = workoutGetStartTime();
    TEST_ASSERT_EQUAL(0, actual_tick);
}

void test_givenWorkoutStartTickSetAndGet_thenValueShouldBeConsistent(void) {
    unsigned long expected_tick = 67890;

    // Set the start tick
    workoutSetStartTime(expected_tick);

    // Get the start tick and verify consistency
    unsigned long actual_tick = workoutGetStartTime();
    TEST_ASSERT_EQUAL(expected_tick, actual_tick);
}

void test_givenMidAcceleration_thenNoStepsShouldBeDetected(void) {
    vector3_t acc_mid = { .x = 150, .y = 150, .z = 150 };  // Combined between thresholds
    bool step_high = false;

    workoutIsStep(acc_mid, &step_high);
    TEST_ASSERT_FALSE(step_high);
    TEST_ASSERT_EQUAL(0, workoutGetStepsTaken());
}

void test_givenWorkoutStartTickSet_thenGetWorkoutStartTickShouldReturnSameValue(void) {
    unsigned long expected_tick = 12345;

    workoutSetStartTime(expected_tick);
    unsigned long actual_tick = workoutGetStartTime();

    TEST_ASSERT_EQUAL(expected_tick, actual_tick);
}

void test_givenNoStepsTaken_thenWorkoutStartTimeShouldSetStartTick(void) {
    unsigned long expected_tick = 54321;

    // Ensure steps are zero
    workoutSetStepsTaken(0);

    // Mock xTaskGetTickCount to return expected_tick
    xTaskGetTickCount_fake.return_val = expected_tick;

    // Call workoutStartTime
    workoutStartTime();

    // Verify that the start tick is set correctly
    unsigned long actual_tick = workoutGetStartTime();
    TEST_ASSERT_EQUAL(expected_tick/1000, actual_tick);
}

void test_givenStepsAlreadyTaken_thenWorkoutStartTimeShouldNotChangeStartTick(void) {
    unsigned long initial_tick = 12345;
    unsigned long new_tick = 54321;

    // Set initial start tick
    workoutSetStartTime(initial_tick);

    // Set steps to a non-zero value
    workoutSetStepsTaken(10);

    // Mock xTaskGetTickCount to return new_tick
    xTaskGetTickCount_fake.return_val = new_tick;

    // Call workoutStartTime
    workoutStartTime();

    // Verify that the start tick remains unchanged
    unsigned long actual_tick = workoutGetStartTime();
    TEST_ASSERT_EQUAL(initial_tick, actual_tick);
}

void test_givenWorkoutStarted_thenElapsedTimeShouldBeCalculatedCorrectly(void) {
    unsigned long start_time = 1;
    unsigned long current_tick = 2000;

    // Mock xTaskGetTickCount to return current_tick
    xTaskGetTickCount_fake.return_val = current_tick;

    // Set the workout start tick
    workoutSetStartTime(start_time);

    // Call workoutTime to update elapsed time
    workoutTime();

    // Verify that the elapsed time is calculated correctly
    unsigned long elapsed_time = workoutGetElapsedTime();
    TEST_ASSERT_EQUAL(current_tick/1000 - start_time, elapsed_time);
}

void test_givenWorkoutNotStarted_thenElapsedTimeShouldBeZero(void) {
    // Ensure workout hasn't started
    workoutSetStartTime(0);

    // Mock xTaskGetTickCount to return any value
    xTaskGetTickCount_fake.return_val = 5000;

    // Call workoutTime to update elapsed time
    workoutTime();

    // Verify that the elapsed time is zero
    unsigned long elapsed_time = workoutGetElapsedTime();
    TEST_ASSERT_EQUAL(0, elapsed_time);
}

void set_avg_pot_value(uint32_t steps)
{
    ADCReadAvg_fake.return_val = steps*MAX_POT_VALUE/MAX_GOAL + 1;
}

void test_goalInit_inits_ADC(void)
{
    // Act
    workoutInit();

    // Assert
    TEST_ASSERT_EQUAL_INT(1, ADCInit_fake.call_count);
}

void test_goalInit_sets_current_goal_to_default(void)
{
    // Act
    workoutInit();

    // Assert
    TEST_ASSERT_EQUAL_INT(TARGET_DISTANCE_DEFAULT, workoutGoalGetCurrent());
}

void test_goalInit_sets_new_goal_to_default(void)
{
    // Act
    workoutInit();

    // Assert
    TEST_ASSERT_EQUAL_INT(TARGET_DISTANCE_DEFAULT, workoutGoalGetNew());
}

/* Test cases - workoutGoalUpdateNew (effectivly tests goalUpdateTask)*/
void test_workoutGoalUpdateNew_gets_average_value(void)
{
    // Act
    workoutGoalUpdateNew();

    // Assert
    TEST_ASSERT_EQUAL_INT(1, ADCReadAvg_fake.call_count);
}

void test_workoutGoalUpdateNew_min_goal(void)
{
    // Arrange
    ADCReadAvg_fake.return_val = 0;
    
    // Act
    workoutGoalUpdateNew();

    // Assert
    TEST_ASSERT_EQUAL_INT(STEP_MIN_GOAL, workoutGoalGetNew());
}

void test_workoutGoalUpdateNew_with_some_steps(void)
{
    // Arrange
    set_avg_pot_value(STEPS_TEST);
    
    // Act
    workoutGoalUpdateNew();
    uint32_t new_goal = workoutGoalGetNew();

    // Assert
    TEST_ASSERT_EQUAL_INT(STEPS_TEST, new_goal);
}

void test_workoutGoalUpdateNew_with_max_steps(void)
{
    // Arrange
    set_avg_pot_value(MAX_STEPS_TEST);
    
    // Act
    workoutGoalUpdateNew();
    uint32_t new_goal = workoutGoalGetNew();

    // Assert
    TEST_ASSERT_EQUAL_INT(MAX_STEPS_TEST, new_goal);
}

void test_goalSetCurrent_and_goalGetCurrent_work_together(void)
{
    // Act
    workoutGoalSetCurrent(STEPS_TEST);
    uint32_t actual_goal = workoutGoalGetCurrent();

    // Assert
    TEST_ASSERT_EQUAL_INT(STEPS_TEST, actual_goal);
}

void test_givenStepsEqualToGoal_thenGoalShouldBeReached(void) {
    // Arrange
    uint32_t goal = 100;
    workoutSetStepsTaken(goal);
    workoutGoalSetCurrent(goal);

    // Act
    workoutGoalReached();

    // Assert
    TEST_ASSERT_EQUAL(goal, workoutGetStepsTaken());
    TEST_ASSERT_EQUAL(goal, workoutGoalGetCurrent());
}

void test_givenStepsGreaterThanGoal_thenGoalShouldBeReached(void) {
    // Arrange
    uint32_t goal = 100;
    workoutSetStepsTaken(goal + 10);
    workoutGoalSetCurrent(goal);

    // Act
    workoutGoalReached();

    // Assert
    TEST_ASSERT_EQUAL(goal + 10, workoutGetStepsTaken());
    TEST_ASSERT_EQUAL(goal, workoutGoalGetCurrent());
}

void test_givenStepsLessThanGoal_thenGoalShouldNotBeReached(void) {
    // Arrange
    uint32_t goal = 100;
    workoutSetStepsTaken(goal - 10);
    workoutGoalSetCurrent(goal);

    // Act
    workoutGoalReached();

    // Assert
    TEST_ASSERT_EQUAL(goal - 10, workoutGetStepsTaken());
    TEST_ASSERT_EQUAL(goal, workoutGoalGetCurrent());
}

void test_givenWorkoutReset_thenStepsShouldBeZero(void) {
    // Arrange
    workoutSetStepsTaken(100); // Set steps to a non-zero value

    // Act
    workoutReset();

    // Assert
    TEST_ASSERT_EQUAL(0, workoutGetStepsTaken());
}

void test_givenWorkoutReset_thenStartTickShouldBeZero(void) {
    // Arrange
    workoutSetStartTime(12345); // Set start tick to a non-zero value

    // Act
    workoutReset();

    // Assert
    TEST_ASSERT_EQUAL(0, workoutGetStartTime());
}

void test_givenWorkoutReset_thenCurrentGoalShouldBeDefault(void) {
    // Arrange
    workoutGoalSetCurrent(5000); // Set current goal to a non-default value

    // Act
    workoutReset();

    // Assert
    TEST_ASSERT_EQUAL(TARGET_DISTANCE_DEFAULT, workoutGoalGetCurrent());
}

void test_givenWorkoutReset_thenNewGoalShouldBeUpdatedToDefault(void) {
    // Arrange
    set_avg_pot_value(5000);        // Simulate a non-default new goal
    workoutGoalUpdateNew();         // Update the new goal

    // Act
    workoutReset();

    // Assert
    TEST_ASSERT_EQUAL(TARGET_DISTANCE_DEFAULT, workoutGoalGetCurrent());
}
