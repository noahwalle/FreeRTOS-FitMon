/*
 * Comms UART HAL Test Suite
 * Mark Day, Noah Walle, Nicholas Dewhurst 
 * ENCE464 2025
 */

#include "comms_protocol.h"

#include "unity.h"
#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "tiva_mocks/uart_mock.h"
#include "tiva_mocks/gpio_mock.h"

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
void test_given_one_char_sent_then_uart_char_put_is_called(void)
{
    const char *test_char = "A";
    commsProtocolSend(test_char);
    TEST_ASSERT_EQUAL(1, UARTCharPut_fake.call_count);
}

void test_given_one_char_sent_correct_char_is_sent(void)
{
    const char *test_char = "A";
    commsProtocolSend(test_char);
    TEST_ASSERT_EQUAL('A', UARTCharPut_fake.arg1_history[0]);
}

void test_given_one_char_received_then_uart_char_get_is_called(void)
{
    char buffer[1];
    commsProtocolReceive(buffer, 0);
    TEST_ASSERT_EQUAL(1, UARTCharGet_fake.call_count);
}

void test_given_one_char_received_correct_char_is_received(void)
{
    char buffer[1];
    UARTCharGet_fake.return_val = 'B';
    commsProtocolReceive(buffer, 0);
    TEST_ASSERT_EQUAL('B', buffer[0]);
}

void test_given_avaiabe_uart_chars_then_uart_chars_avail_is_called(void)
{
    commsProtocolAvailable();
    TEST_ASSERT_EQUAL(1, UARTCharsAvail_fake.call_count);
}

void test_given_uart_chars_available_then_return_value_is_positive(void)
{
    UARTCharsAvail_fake.return_val = 1;
    int available = commsProtocolAvailable();
    TEST_ASSERT_TRUE(available > 0);
}

void test_given_uart_chars_not_available_then_return_value_is_zero(void)
{
    UARTCharsAvail_fake.return_val = 0;
    int available = commsProtocolAvailable();
    TEST_ASSERT_EQUAL(0, available);
}

void test_given_empty_uart_buffer_then_clear_uart_buffer_is_called(void)
{
    commsProtocolClear();
    TEST_ASSERT_EQUAL(1, UARTCharsAvail_fake.call_count);
}

void test_given_empty_uart_buffer_then_clear_empty_buffer(void)
{
    UARTCharsAvail_fake.return_val = 0;
    commsProtocolClear();
    TEST_ASSERT_EQUAL(0, UARTCharGet_fake.call_count);
}
