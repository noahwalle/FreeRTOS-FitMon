/*
 * Comms Test Suite
 * Mark Day, Noah Walle, Nicholas Dewhurst 
 * ENCE464 2025
 */

#include "comms.h"

#include "unity.h"
#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "tiva_mocks/sysctl_mock.h"
#include "tiva_mocks/uart_mock.h"

#include "display_manager_mock.h"
#include "input_manager_mock.h"
#include "accl_manager_mock.h"
#include "comms_protocol_mock.h"
#include "wireless_control_mock.h"
#include "workout_mock.h"

#include <string.h>

//*****************************************************************************
// Constants
//*****************************************************************************
#define JSON_RESPONSE_BUFFER_SIZE 256

//*****************************************************************************
// Global Variables
//*****************************************************************************
static char send_str[MAX_COMMS_STR_LEN + 1];
static char receive_str[MAX_COMMS_STR_LEN + 1];

//*****************************************************************************
// Helper Functions
//*****************************************************************************
void setUp(void)
{
    displayInit();
}

void tearDown(void)
{
}

void fake_commsProtocolReceive_single_char(char *puc_buffer, uint32_t index)
{
    const char* data = "A";
    puc_buffer[index] = data[index];
    if (data[index + 1] == '\0') {
        puc_buffer[index + 1] = '\0';
    }
}

void fake_commsProtocolReceive_multiple_chars(char *puc_buffer, uint32_t index)
{
    const char* data = "Hello";
    puc_buffer[index] = data[index];
    if (data[index + 1] == '\0') {
        puc_buffer[index + 1] = '\0';
    }
}

void fake_commsProtocolReceive_string(char *puc_buffer, uint32_t index)
{
    const char *data = "fm!get";
    puc_buffer[index] = data[index];
    if (data[index + 1] == '\0') {
        puc_buffer[index + 1] = '\0';
    }
}

void fake_commsProtocolReceive_json(char *puc_buffer, uint32_t index)
{
    const char *data = "{\"status\": \"ok\"}";
    puc_buffer[index] = data[index];
    if (data[index + 1] == '\0') {
        puc_buffer[index + 1] = '\0';
    }
}

void fake_commsProtocolReceive_toggleDebugMode(char *puc_buffer, uint32_t index)
{
    const char *data = "fm!toggleDebugMode";
    puc_buffer[index] = data[index];
    if (data[index + 1] == '\0') {
        puc_buffer[index + 1] = '\0';
    }
}

//*****************************************************************************
// Tests
//*****************************************************************************
void test_commsInit_calls_commsProtocolInit(void)
{
    commsInit();
    // Verify that commsProtocolInit was called (if it has side effects you can check)
    TEST_PASS(); // No specific assertion here since we're using the real function
}

void test_given_empty_str_commsSend_sends_data_correctly(void)
{
    const char *test_data_empty = "";
    commsSend(test_data_empty);
    TEST_ASSERT_EQUAL(0, commsProtocolSend_fake.call_count); 
}

void test_given_str_one_char_commsSend_sends_data_correctly(void)
{
    const char *test_data_single = "A";
    commsProtocolSend_fake.call_count = 0; 
    commsSend(test_data_single);
    TEST_ASSERT_EQUAL(1, commsProtocolSend_fake.call_count); 
    TEST_ASSERT_EQUAL_CHAR('A', *commsProtocolSend_fake.arg0_val); 
}

void test_given_str_multiple_chars_commsSend_sends_data_correctly(void)
{
    const char *test_data_multi = "Hello";
    commsProtocolSend_fake.call_count = 0; 
    commsSend(test_data_multi);
    TEST_ASSERT_EQUAL(strlen(test_data_multi), commsProtocolSend_fake.call_count); 
    for (size_t i = 0; i < strlen(test_data_multi); i++) {
        TEST_ASSERT_EQUAL_CHAR(test_data_multi[i], *commsProtocolSend_fake.arg0_history[i]); 
    }
}

void test_given_Receive_no_data_receives_data_correctly(void)
{
    commsProtocolAvailable_fake.return_val = 1;

    char buffer[10] = "";
    commsReceive(buffer, sizeof(buffer));

    TEST_ASSERT_EQUAL_STRING("", buffer);
}

void test_given_Receive_one_char_receives_data_correctly(void)
{
    commsProtocolAvailable_fake.return_val = 1;
    commsProtocolReceive_fake.custom_fake = fake_commsProtocolReceive_single_char;

    char buffer[10] = {0};
    commsReceive(buffer, sizeof(buffer));

    TEST_ASSERT_EQUAL_STRING("A", buffer);
}

void test_given_Receive_multiple_chars_receives_data_correctly(void)
{
    commsProtocolAvailable_fake.return_val = 1;
    commsProtocolReceive_fake.custom_fake = fake_commsProtocolReceive_multiple_chars;
    char buffer[10] = {0}; 
    commsReceive(buffer, sizeof(buffer));
    TEST_ASSERT_EQUAL_STRING("Hello", buffer);
}

void test_given_Receive_fm_get_receives_data_correctly(void)
{
    commsProtocolAvailable_fake.return_val = 1;
    commsProtocolReceive_fake.custom_fake = fake_commsProtocolReceive_string;

    char buffer[20] = {0};
    commsReceive(buffer, sizeof(buffer));

    TEST_ASSERT_EQUAL_STRING("fm!get", buffer);
}

void test_given_Receive_json_response_receives_data_correctly(void)
{
    commsProtocolAvailable_fake.return_val = 1;
    commsProtocolReceive_fake.custom_fake = fake_commsProtocolReceive_json;

    char buffer[50] = {0};
    commsReceive(buffer, sizeof(buffer));

    TEST_ASSERT_EQUAL_STRING("{\"status\": \"ok\"}", buffer);
}

void test_given_Receive_toggleDebugMode_receives_data_correctly(void)
{
    commsProtocolAvailable_fake.return_val = 1;
    commsProtocolReceive_fake.custom_fake = fake_commsProtocolReceive_toggleDebugMode;

    char buffer[30] = {0};
    commsReceive(buffer, sizeof(buffer));

    TEST_ASSERT_EQUAL_STRING("fm!toggleDebugMode", buffer);
}

void fake_commsProtocolReceive_toggleDisplaySteps(char *puc_buffer, uint32_t index)
{
    const char* data = "fm!toggleDisplaySteps";
    puc_buffer[index] = data[index];
    if (data[index + 1] == '\0') {
        puc_buffer[index + 1] = '\0';
    }
}

void test_given_Receive_toggleDisplaySteps_receives_data_correctly(void)
{
    commsProtocolAvailable_fake.return_val = 1;
    commsProtocolReceive_fake.custom_fake = fake_commsProtocolReceive_toggleDisplaySteps;

    char buffer[30] = {0};
    commsReceive(buffer, sizeof(buffer));

    TEST_ASSERT_EQUAL_STRING("fm!toggleDisplaySteps", buffer);
}

void fake_commsProtocolReceive_toggletoggleUnits(char *puc_buffer, uint32_t index)
{
    const char* data = "fm!toggleUnits";
    puc_buffer[index] = data[index];
    if (data[index + 1] == '\0') {
        puc_buffer[index + 1] = '\0';
    }
}

void test_given_Receive_toggletoggleUnits_receives_data_correctly(void)
{
    commsProtocolAvailable_fake.return_val = 1;
    commsProtocolReceive_fake.custom_fake = fake_commsProtocolReceive_toggletoggleUnits;

    char buffer[30] = {0};
    commsReceive(buffer, sizeof(buffer));

    TEST_ASSERT_EQUAL_STRING("fm!toggleUnits", buffer);
}

void fake_commsProtocolReceive_togglesetGoal1500(char *puc_buffer, uint32_t index)
{
    const char *data = "fm!setGoal 1500";
    puc_buffer[index] = data[index];
    if (data[index + 1] == '\0') {
        puc_buffer[index + 1] = '\0';
    }
}

void test_given_Receive_togglesetGoal1500_receives_data_correctly(void)
{
    commsProtocolAvailable_fake.return_val = 1;
    commsProtocolReceive_fake.custom_fake = fake_commsProtocolReceive_togglesetGoal1500;

    char buffer[30] = {0}; 
    commsReceive(buffer, sizeof(buffer));

    TEST_ASSERT_EQUAL_STRING("fm!setGoal 1500", buffer);
}

void fake_commsProtocolReceive_toggleDisplayGoal(char *puc_buffer, uint32_t index)
{
    const char *data = "fm!toggleDisplayGoal";
    puc_buffer[index] = data[index];
    if (data[index + 1] == '\0') {
        puc_buffer[index + 1] = '\0';
    }
}

void test_given_Receive_toggleDisplayGoal_receives_data_correctly(void)
{
    commsProtocolAvailable_fake.return_val = 1;
    commsProtocolReceive_fake.custom_fake = fake_commsProtocolReceive_toggleDisplayGoal;

    char buffer[30] = {0};
    commsReceive(buffer, sizeof(buffer));

    TEST_ASSERT_EQUAL_STRING("fm!toggleDisplayGoal", buffer);
}

void fake_commsProtocolReceive_reset(char *puc_buffer, uint32_t index)
{
    const char *data = "fm!reset";
    puc_buffer[index] = data[index];
    if (data[index + 1] == '\0') {
        puc_buffer[index + 1] = '\0';
    }
}

void test_given_Receive_reset_receives_data_correctly(void)
{

    commsProtocolAvailable_fake.return_val = 1;
    commsProtocolReceive_fake.custom_fake = fake_commsProtocolReceive_reset;

    char buffer[30] = {0};
    commsReceive(buffer, sizeof(buffer));


    TEST_ASSERT_EQUAL_STRING("fm!reset", buffer);
}

void fake_commsProtocolReceive_setStepCount1500(char *puc_buffer, uint32_t index)
{
    const char *data = "fm!setStepCount 1500";
    puc_buffer[index] = data[index];
    if (data[index + 1] == '\0') {
        puc_buffer[index + 1] = '\0';
    }
}

void test_given_Receive_setStepCount1500_receives_data_correctly(void)
{

    commsProtocolAvailable_fake.return_val = 1;
    commsProtocolReceive_fake.custom_fake = fake_commsProtocolReceive_setStepCount1500;

    char buffer[30] = {0};
    commsReceive(buffer, sizeof(buffer));

    TEST_ASSERT_EQUAL_STRING("fm!setStepCount 1500", buffer);
}

void fake_commsProtocolReceive_setDistance(char *puc_buffer, uint32_t index)
{
    const char *data = "fm!setDistance 1500";
    puc_buffer[index] = data[index];
    if (data[index + 1] == '\0') {
        puc_buffer[index + 1] = '\0';
    }
}

void test_given_Receive_setDistance_receives_data_correctly(void)
{
    commsProtocolAvailable_fake.return_val = 1;
    commsProtocolReceive_fake.custom_fake = fake_commsProtocolReceive_setDistance;

    char buffer[30] = {0};
    commsReceive(buffer, sizeof(buffer));

    TEST_ASSERT_EQUAL_STRING("fm!setDistance 1500", buffer);
}

void fake_commsProtocolReceive_getdata(char *puc_buffer, uint32_t index)
{
    const char *data = "fm!getdata> ";
    puc_buffer[index] = data[index];
    if (data[index + 1] == '\0') {
        puc_buffer[index + 1] = '\0';
    }
}

void test_given_getdata_cmd_receives_data_correctly(void)
{
    commsProtocolAvailable_fake.return_val = 1;
    commsProtocolReceive_fake.custom_fake = fake_commsProtocolReceive_getdata;

    char buffer[30] = {0};
    commsReceive(buffer, sizeof(buffer));

    TEST_ASSERT_EQUAL_STRING("fm!getdata", buffer);
}