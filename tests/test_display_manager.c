/*
 * Display Manager Test Suite
 * Mark Day, Noah Walle, Nicholas Dewhurst 
 * ENCE464 2025
 */

#include "display_manager.h"

#include "unity.h"
#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "tiva_mocks/adc_mock.h"
#include "tiva_mocks/sysctl_mock.h"
#include "FreeRTOS_mock.h"
#include "OrbitOLEDInterface_mock.h"
#include "workout_mock.h"
#include "accl_manager_mock.h"
#include "mutex_mock.h"

//*****************************************************************************
// Constants
//*****************************************************************************
#define DISPLAY_MODE_TEST       DISPLAY_GOAL
#define DISPLAY_UNITS_TEST      DISPLAY_UNITS_ALTERNATE
#define STEPS_TEST              250
#define GOAL_TEST               500
#define NEW_GOAL_TEST           2500
#define NEW_GOAL_TEST_LARGE_SI  11200
#define NEW_GOAL_TEST_LARGE_ALT 18000
#define SECONDS_TEST            90
#define ROWS                    3
#define DISPLAY_WIDTH           16
#define MESSAGE_TEST            "test message"

//*****************************************************************************
// Global Variables
//*****************************************************************************
char OLEDStringDraw_arg0_val[ROWS][DISPLAY_WIDTH+1] = {"","",""};

//*****************************************************************************
// Helper Functions
//*****************************************************************************
static void OLEDStringDraw_get_str(const char *pcStr, uint32_t ulColumn, uint32_t ulRow)
{
    uint8_t i = 0;
    uint8_t call_count = OLEDStringDraw_fake.call_count-1;
    while (pcStr[i] != '\0' && i < DISPLAY_WIDTH + 1) {
        OLEDStringDraw_arg0_val[call_count][i] = pcStr[i];
        i++;
    }
}

void reset_fff(void)
{
    FFF_ADC_FAKES_LIST(RESET_FAKE);
    FFF_SYSCTL_FAKES_LIST(RESET_FAKE);
    FFF_FREERTOS_MOCK_LIST(RESET_FAKE);
    FFF_WORKOUT_MOCK_LIST(RESET_FAKE);
    FFF_ACCL_MANAGER_MOCK_LIST(RESET_FAKE);
    FFF_MUTEX_MOCK_LIST(RESET_FAKE);
    FFF_ORBITOLEDINTERFACE_MOCK_LIST(RESET_FAKE);
    FFF_RESET_HISTORY();
    SysCtlPeripheralReady_fake.return_val = true;
}

static void reset_OLEDStringDraw_arg0_val(void)
{
    for (uint8_t i = 0; i < ROWS; i++) {
        uint8_t j = 0;
        while (OLEDStringDraw_arg0_val[i][j] != '\0') {
            OLEDStringDraw_arg0_val[i][j] = 0;
            j++;
        }
        OLEDStringDraw_arg0_val[i][j] = 0;
        OLEDStringDraw_arg0_val[i][0] = '\0';
    }
}

static void assert_OLEDStringDraw_col(uint8_t col, uint8_t calls)
{
    TEST_ASSERT_EQUAL(calls, OLEDStringDraw_fake.call_count);
    for (uint8_t i = 0; i <= calls; i++) {
        TEST_ASSERT_EQUAL(col, OLEDStringDraw_fake.arg1_history[i]);
    }
}

static void arrange_displayUpdate(displayMode_t displayMode, displayUnits_t units)
{
    displaySetMode(displayMode);
    displaySetUnits(units);
    reset_fff();
    workoutGetStepsTaken_fake.return_val = STEPS_TEST;
    workoutGoalGetCurrent_fake.return_val = GOAL_TEST;
    OLEDStringDraw_fake.custom_fake = OLEDStringDraw_get_str;
}

void setUp(void)
{
    reset_OLEDStringDraw_arg0_val();
    displayInit();
    reset_fff();
}

void tearDown(void)
{

}

//*****************************************************************************
// Tests
//*****************************************************************************
void test_displayInit_inits_OLED(void)
{
    // Act
    displayInit();

    // Assert
    TEST_ASSERT_EQUAL(1, OLEDInitialise_fake.call_count);
}

void test_displayInit_sets_default_display_mode(void)
{
    // Act
    displayInit();
    
    // Assert
    TEST_ASSERT_EQUAL(DISPLAY_STEPS, displayGetMode());
}

void test_displayInit_sets_default_inits(void)
{
    // Act
    displayInit();
    
    // Assert
    TEST_ASSERT_EQUAL(DISPLAY_UNITS_SI, displayGetUnits());
}

void test_displayUpdate_display_steps_si(void)
{
    // Arrange
    arrange_displayUpdate(DISPLAY_STEPS, DISPLAY_UNITS_SI);

    // Act
    displayUpdate(SECONDS_TEST);

    // Assert
    uint32_t rows[] = {0,1,2};
    uint8_t calls = 3;
    assert_OLEDStringDraw_col(0, calls);
    TEST_ASSERT_EQUAL_UINT32_ARRAY(rows, OLEDStringDraw_fake.arg2_history,calls);
    TEST_ASSERT_EQUAL_STRING("                ",OLEDStringDraw_arg0_val[rows[0]]);
    TEST_ASSERT_EQUAL_STRING("    250 steps   ",OLEDStringDraw_arg0_val[rows[1]]);
    TEST_ASSERT_EQUAL_STRING("   Time: 1:30   ",OLEDStringDraw_arg0_val[rows[2]]);
}

void test_displayUpdate_display_steps_alt(void)
{
    // Arrange
    arrange_displayUpdate(DISPLAY_STEPS, DISPLAY_UNITS_ALTERNATE);

    // Act
    displayUpdate(SECONDS_TEST);

    // Assert
    uint32_t rows[] = {0,1,2};
    uint8_t calls = 3;
    assert_OLEDStringDraw_col(0, calls);
    TEST_ASSERT_EQUAL_UINT32_ARRAY(rows, OLEDStringDraw_fake.arg2_history,calls);
    TEST_ASSERT_EQUAL_STRING("                ",OLEDStringDraw_arg0_val[rows[0]]);
    TEST_ASSERT_EQUAL_STRING("  50 % of goal  ",OLEDStringDraw_arg0_val[rows[1]]);
    TEST_ASSERT_EQUAL_STRING("   Time: 1:30   ",OLEDStringDraw_arg0_val[rows[2]]);
}

void test_displayUpdate_display_distance_si(void)
{
    // Arrange
    arrange_displayUpdate(DISPLAY_DISTANCE, DISPLAY_UNITS_SI);

    // Act
    displayUpdate(SECONDS_TEST);

    // Assert
    uint32_t rows[] = {1,0,2};
    uint8_t calls = 3;
    assert_OLEDStringDraw_col(0, calls);
    TEST_ASSERT_EQUAL_UINT32_ARRAY(rows, OLEDStringDraw_fake.arg2_history,calls);
    TEST_ASSERT_EQUAL_STRING(" Dist: 0.225 km ",OLEDStringDraw_arg0_val[rows[0]]);
    TEST_ASSERT_EQUAL_STRING("   Time: 1:30   ",OLEDStringDraw_arg0_val[rows[1]]);
    TEST_ASSERT_EQUAL_STRING("  Speed 7 kph   ",OLEDStringDraw_arg0_val[rows[2]]);
}

void test_displayUpdate_display_distance_alt(void)
{
    // Arrange
    arrange_displayUpdate(DISPLAY_DISTANCE, DISPLAY_UNITS_ALTERNATE);


    // Act
    displayUpdate(SECONDS_TEST);

    // Assert
    uint32_t rows[] = {1,0,2};
    uint8_t calls = 3;
    assert_OLEDStringDraw_col(0, calls);
    TEST_ASSERT_EQUAL_UINT32_ARRAY(rows, OLEDStringDraw_fake.arg2_history,calls);
    TEST_ASSERT_EQUAL_STRING(" Dist: 0.139 mi ",OLEDStringDraw_arg0_val[rows[0]]);
    TEST_ASSERT_EQUAL_STRING("   Time: 1:30   ",OLEDStringDraw_arg0_val[rows[1]]);
    TEST_ASSERT_EQUAL_STRING("  Speed 4 mph   ",OLEDStringDraw_arg0_val[rows[2]]);
}

void test_displayUpdate_display_distance_alt_0_sec(void)
{
    // Arrange
    arrange_displayUpdate(DISPLAY_DISTANCE, DISPLAY_UNITS_ALTERNATE);


    // Act
    displayUpdate(0);

    // Assert
    uint32_t rows[] = {1,0,2};
    uint8_t calls = 3;
    assert_OLEDStringDraw_col(0, calls);
    TEST_ASSERT_EQUAL_UINT32_ARRAY(rows, OLEDStringDraw_fake.arg2_history,calls);
    TEST_ASSERT_EQUAL_STRING(" Dist: 0.139 mi ",OLEDStringDraw_arg0_val[rows[0]]);
    TEST_ASSERT_EQUAL_STRING("   Time: 0:00   ",OLEDStringDraw_arg0_val[rows[1]]);
    TEST_ASSERT_EQUAL_STRING(" Speed 502 mph  ",OLEDStringDraw_arg0_val[rows[2]]);
}

void test_displayUpdate_display_goal_si(void)
{
    // Arrange
    arrange_displayUpdate(DISPLAY_GOAL, DISPLAY_UNITS_SI);
    workoutGoalGetNew_fake.return_val = NEW_GOAL_TEST;

    // Act
    displayUpdate(SECONDS_TEST);

    // Assert
    uint32_t rows[] = {0,2,1};
    uint8_t calls = 3;
    assert_OLEDStringDraw_col(0, calls);
    TEST_ASSERT_EQUAL_UINT32_ARRAY(rows, OLEDStringDraw_fake.arg2_history,calls);
    TEST_ASSERT_EQUAL_STRING("   Set goal:    ",OLEDStringDraw_arg0_val[rows[0]]);
    TEST_ASSERT_EQUAL_STRING("2500 stps/2.2km ",OLEDStringDraw_arg0_val[rows[1]]);
    TEST_ASSERT_EQUAL_STRING(" Current: 500   ",OLEDStringDraw_arg0_val[rows[2]]);
}

void test_displayUpdate_display_goal_alt(void)
{
    // Arrange
    arrange_displayUpdate(DISPLAY_GOAL, DISPLAY_UNITS_ALTERNATE);
    workoutGoalGetNew_fake.return_val = NEW_GOAL_TEST;

    // Act
    displayUpdate(SECONDS_TEST);

    // Assert
    uint32_t rows[] = {0,2,1};
    uint8_t calls = 3;
    assert_OLEDStringDraw_col(0, calls);
    TEST_ASSERT_EQUAL_UINT32_ARRAY(rows, OLEDStringDraw_fake.arg2_history,calls);
    TEST_ASSERT_EQUAL_STRING("   Set goal:    ",OLEDStringDraw_arg0_val[rows[0]]);
    TEST_ASSERT_EQUAL_STRING("2500 stps/1.3mi ",OLEDStringDraw_arg0_val[rows[1]]);
    TEST_ASSERT_EQUAL_STRING(" Current: 500   ",OLEDStringDraw_arg0_val[rows[2]]);
    
}

void test_displayUpdate_display_goal_si_large(void)
{
    // Arrange
    arrange_displayUpdate(DISPLAY_GOAL, DISPLAY_UNITS_SI);
    workoutGoalGetNew_fake.return_val = NEW_GOAL_TEST_LARGE_SI;

    // Act
    displayUpdate(SECONDS_TEST);

    // Assert
    uint32_t rows[] = {0,2,1};
    uint8_t calls = 3;
    assert_OLEDStringDraw_col(0, calls);
    TEST_ASSERT_EQUAL_UINT32_ARRAY(rows, OLEDStringDraw_fake.arg2_history,calls);
    TEST_ASSERT_EQUAL_STRING("   Set goal:    ",OLEDStringDraw_arg0_val[rows[0]]);
    TEST_ASSERT_EQUAL_STRING("11200 stps/10km ",OLEDStringDraw_arg0_val[rows[1]]);
    TEST_ASSERT_EQUAL_STRING(" Current: 500   ",OLEDStringDraw_arg0_val[rows[2]]);
}

void test_displayUpdate_display_goal_alt_large(void)
{
    // Arrange
    arrange_displayUpdate(DISPLAY_GOAL, DISPLAY_UNITS_ALTERNATE);
    workoutGoalGetNew_fake.return_val = NEW_GOAL_TEST_LARGE_ALT;

    // Act
    displayUpdate(SECONDS_TEST);

    // Assert
    uint32_t rows[] = {0,2,1};
    uint8_t calls = 3;
    assert_OLEDStringDraw_col(0, calls);
    TEST_ASSERT_EQUAL_UINT32_ARRAY(rows, OLEDStringDraw_fake.arg2_history,calls);
    TEST_ASSERT_EQUAL_STRING("   Set goal:    ",OLEDStringDraw_arg0_val[rows[0]]);
    TEST_ASSERT_EQUAL_STRING("18000 stps/10mi ",OLEDStringDraw_arg0_val[rows[1]]);
    TEST_ASSERT_EQUAL_STRING(" Current: 500   ",OLEDStringDraw_arg0_val[rows[2]]);
    
}

void test_displaySetFlashMessage_sets_message(void)
{
    // Act
    arrange_displayUpdate(DISPLAY_STEPS, DISPLAY_UNITS_SI);
    displaySetFlashMessage(MESSAGE_TEST);
    displayUpdate(SECONDS_TEST);

    // Assert
    uint32_t rows[] = {0,1,2};
    uint8_t calls = 3;
    assert_OLEDStringDraw_col(0, calls);
    TEST_ASSERT_EQUAL_UINT32_ARRAY(rows, OLEDStringDraw_fake.arg2_history,calls);
    TEST_ASSERT_EQUAL_STRING("                ",OLEDStringDraw_arg0_val[rows[0]]);
    TEST_ASSERT_EQUAL_STRING("  test message  ",OLEDStringDraw_arg0_val[rows[1]]);
    TEST_ASSERT_EQUAL_STRING("                ",OLEDStringDraw_arg0_val[rows[2]]);
}

void test_displayResetFlashMessage_resets_message(void)
{
    // Arrange
    displaySetFlashMessage(MESSAGE_TEST);
    displayUpdate(SECONDS_TEST);
    arrange_displayUpdate(DISPLAY_STEPS, DISPLAY_UNITS_SI);

    // Act
    displayResetFlashMessage();
    displayUpdate(SECONDS_TEST);

    // Assert
    uint32_t rows[] = {0,1,2};
    uint8_t calls = 3;
    assert_OLEDStringDraw_col(0, calls);
    TEST_ASSERT_EQUAL_UINT32_ARRAY(rows, OLEDStringDraw_fake.arg2_history,calls);
    TEST_ASSERT_EQUAL_STRING("                ",OLEDStringDraw_arg0_val[rows[0]]);
    TEST_ASSERT_EQUAL_STRING("    250 steps   ",OLEDStringDraw_arg0_val[rows[1]]);
    TEST_ASSERT_EQUAL_STRING("   Time: 1:30   ",OLEDStringDraw_arg0_val[rows[2]]);
}

void test_displaySetMode_sets_the_mode(void)
{
    // Act
    displaySetMode(DISPLAY_MODE_TEST);

    // Assert
    TEST_ASSERT_EQUAL(DISPLAY_MODE_TEST, displayGetMode());
}

void test_displayCycleModeForwards_cycles_forwards(void)
{
    // Arrange
    displaySetMode(0);

    // Act
    displayCycleModeForwards();

    // Assert
    TEST_ASSERT_EQUAL(1,displayGetMode());
}

void test_displayCycleModeForwards_loops(void)
{
    // Arrange
    displaySetMode(DISPLAY_NUM_STATES-1);
    
    // Act
    displayCycleModeForwards();

    // Assert
    TEST_ASSERT_EQUAL(0,displayGetMode());
}

void test_displayCycleModeBackwards_cycles_backwards(void)
{
    // Arrange
    displaySetMode(1);

    // Act
    displayCycleModeBackwards();

    // Assert
    TEST_ASSERT_EQUAL(0,displayGetMode());
}

void test_displayCycleModeBackwards_loops(void)
{
    // Arrange
    displaySetMode(0);
    
    // Act
    displayCycleModeBackwards();

    // Assert
    TEST_ASSERT_EQUAL(DISPLAY_NUM_STATES-1,displayGetMode());
}

void test_displaySetUnits_sets_units(void)
{
    // Act
    displaySetUnits(DISPLAY_UNITS_TEST);

    // Assert
    TEST_ASSERT_EQUAL(DISPLAY_UNITS_TEST,displayGetUnits());
}

void test_displayCycleUnits_cycles_forwards(void)
{
    // Arrange
    displaySetUnits(0);

    // Act
    displayCycleUnits();

    // Assert
    TEST_ASSERT_EQUAL(1,displayGetUnits());
}

void test_displayCycleUnits_loops(void)
{
    // Arrange
    displaySetUnits(DISPLAY_UNITS_NUM-1);
    
    // Act
    displayCycleUnits();

    // Assert
    TEST_ASSERT_EQUAL(0,displayGetUnits());
}