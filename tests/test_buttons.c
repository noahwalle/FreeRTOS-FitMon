/*
 * Buttons Test Suite
 * Mark Day, Noah Walle, Nicholas Dewhurst 
 * ENCE464 2025
 */

#include "buttons.h"

#include "unity.h"
#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "buttons_HAL_mock.h"

//*****************************************************************************
// Helper Functions
//*****************************************************************************
void setUp(void)
{
    RESET_FAKE(buttonInitHAL);
    RESET_FAKE(buttonUpRead);
    RESET_FAKE(buttonDownRead);
    RESET_FAKE(buttonLeftRead);
    RESET_FAKE(buttonRightRead);
    buttonsInit();
}

void tearDown(void)
{
}

//*****************************************************************************
// Tests
//*****************************************************************************
void test_buttonsInit_calls_HAL_and_buttons_are_not_down(void)
{
    // Given: buttonsInit called in setUp
    // Then: HAL init called, all buttons are not down (normal state)
    TEST_ASSERT_EQUAL(1, buttonInitHAL_fake.call_count);
    for (int i = 0; i < NUM_BUTS-2; i++) {
        TEST_ASSERT_FALSE(isDown(i)); // Assuming normal is not down
        TEST_ASSERT_EQUAL(NO_CHANGE, buttonCheck(i));
    }
    for (int i = 2; i < NUM_BUTS; i++) {
        TEST_ASSERT_TRUE(isDown(i)); // Assuming normal is down
        TEST_ASSERT_EQUAL(NO_CHANGE, buttonCheck(i));
    }
}

void test_buttonsUpdate_no_change_resets_flags(void)
{
    // Given: All buttons in normal state
    buttonUpRead_fake.return_val = UP_BUT_NORMAL;
    buttonDownRead_fake.return_val = DOWN_BUT_NORMAL;
    buttonLeftRead_fake.return_val = LEFT_BUT_NORMAL;
    buttonRightRead_fake.return_val = RIGHT_BUT_NORMAL;

    // When: updateButtons called
    buttonsUpdate();

    // Then: No button flags set, buttonCheck returns NO_CHANGE
    for (int i = 0; i < NUM_BUTS; i++) {
        TEST_ASSERT_EQUAL(NO_CHANGE, buttonCheck(i));
    }
}

void test_buttonsUpdate_one_button_changes_after_polls(void)
{
    // Given: UP button changes state for NUM_BUT_POLLS times
    for (int poll = 0; poll < NUM_BUT_POLLS; poll++) {
        buttonUpRead_fake.return_val = !UP_BUT_NORMAL;
        buttonDownRead_fake.return_val = DOWN_BUT_NORMAL;
        buttonLeftRead_fake.return_val = LEFT_BUT_NORMAL;
        buttonRightRead_fake.return_val = RIGHT_BUT_NORMAL;
        buttonsUpdate();
    }

    // When: buttonCheck called for UP
    uint8_t result = buttonCheck(UP);

    // Then: UP button should be PUSHED, others NO_CHANGE
    TEST_ASSERT_EQUAL(PUSHED, result);
    for (int i = 1; i < NUM_BUTS; i++) {
        TEST_ASSERT_EQUAL(NO_CHANGE, buttonCheck(i));
    }
    TEST_ASSERT_TRUE(isDown(UP));
}

void test_buttonsUpdate_multiple_buttons_change_below_threshold(void)
{
    // Given: UP and DOWN buttons change state less than NUM_BUT_POLLS times
    for (int poll = 0; poll < NUM_BUT_POLLS - 1; poll++) {
        buttonUpRead_fake.return_val = !UP_BUT_NORMAL;
        buttonDownRead_fake.return_val = !DOWN_BUT_NORMAL;
        buttonLeftRead_fake.return_val = LEFT_BUT_NORMAL;
        buttonRightRead_fake.return_val = RIGHT_BUT_NORMAL;
        buttonsUpdate();
    }

    // When: buttonCheck called
    for (int i = 0; i < NUM_BUTS; i++) {
        TEST_ASSERT_EQUAL(NO_CHANGE, buttonCheck(i));
    }
    TEST_ASSERT_FALSE(isDown(UP));
    TEST_ASSERT_FALSE(isDown(DOWN));
}

void test_buttonCheck_returns_RELEASED_and_clears_flag(void)
{
    // Given: UP button pressed and released
    for (int poll = 0; poll < NUM_BUT_POLLS; poll++) {
        buttonUpRead_fake.return_val = !UP_BUT_NORMAL;
        buttonDownRead_fake.return_val = DOWN_BUT_NORMAL;
        buttonLeftRead_fake.return_val = LEFT_BUT_NORMAL;
        buttonRightRead_fake.return_val = RIGHT_BUT_NORMAL;
        buttonsUpdate();
    }
    // Simulate release
    for (int poll = 0; poll < NUM_BUT_POLLS; poll++) {
        buttonUpRead_fake.return_val = UP_BUT_NORMAL;
        buttonsUpdate();
    }

    // When: buttonCheck called for UP
    uint8_t result = buttonCheck(UP);

    // Then: UP button should be RELEASED
    TEST_ASSERT_EQUAL(RELEASED, result);
    TEST_ASSERT_FALSE(isDown(UP));
}

void test_isDown_reflects_button_state(void)
{
    // Given: LEFT button pressed
    for (int poll = 0; poll < NUM_BUT_POLLS; poll++) {
        buttonLeftRead_fake.return_val = !LEFT_BUT_NORMAL;
        buttonUpRead_fake.return_val = UP_BUT_NORMAL;
        buttonDownRead_fake.return_val = DOWN_BUT_NORMAL;
        buttonRightRead_fake.return_val = RIGHT_BUT_NORMAL;
        buttonsUpdate();
    }
    TEST_ASSERT_FALSE(isDown(LEFT));
    TEST_ASSERT_TRUE(isDown(RIGHT));
    TEST_ASSERT_FALSE(isDown(UP));
    TEST_ASSERT_FALSE(isDown(DOWN));
}