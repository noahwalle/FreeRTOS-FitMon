/*
 * Average Test Suite
 * Mark Day, Noah Walle, Nicholas Dewhurst 
 * ENCE464 2025
 */

#include "unity.h"

#include "average.h"

//*****************************************************************************
// Constants
//*****************************************************************************
#define BUFFER_SIZE 5

//*****************************************************************************
// Global Variables
//*****************************************************************************
average_t* buffer;
static int16_t entry = 5;

//*****************************************************************************
// helper functions
//*****************************************************************************
void setUp(void)
{
    buffer = averageInit(BUFFER_SIZE);
}

void tearDown(void)
{
    averageFree(&buffer);
    buffer = NULL;
}


//*****************************************************************************
// Test Cases
//*****************************************************************************
void test_given_empty_buffer_then_size_correct()
{
    // Assert
    TEST_ASSERT_EQUAL(BUFFER_SIZE, averageGetBufferSize(buffer));
}

void test_given_empty_buffer_then_average_is_zero()
{
    // Assert
    TEST_ASSERT_EQUAL(0, averageGet(buffer));
}

void test_given_one_entry_then_returns_the_value(void)
{
    // Arrange
    averageWrite(buffer, entry);

    // Assert
    TEST_ASSERT_EQUAL(entry, averageRead(buffer));
}

void test_given_one_entry_then_returns_the_correct_average(void)
{
    // Arrange
    averageWrite(buffer, entry);

    // Assert
    TEST_ASSERT_EQUAL(1, averageGet(buffer));
}

void test_given_multiple_entries_then_returns_the_correct_average(void)
{
    // Arrange
    averageWrite(buffer, entry);
    averageWrite(buffer, entry+1);
    averageWrite(buffer, entry-1);
    averageWrite(buffer, entry+2);
    averageWrite(buffer, entry-2);

    // Assert
    TEST_ASSERT_EQUAL(entry, averageGet(buffer));
}

void test_given_full_buffer_overwrites_oldest_value(void)
{
    // Arrange
    for (int i = 0; i < BUFFER_SIZE+1; i++) {
        averageWrite(buffer, entry + i);
    }

    // Assert
    TEST_ASSERT_EQUAL(10, averageRead(buffer));
}

void test_given_buffer_when_reading_then_reads_in_order(void)
{
    // Arrange
    for (int i = 0; i < BUFFER_SIZE; i++) {
        averageWrite(buffer, entry + i);
    }

    // Act & Assert
    for (int i = 0; i < BUFFER_SIZE; i++) {
        TEST_ASSERT_EQUAL(entry + i, averageRead(buffer));
    }
}

void test_given_buffer_when_reading_then_wraps_around(void)
{
    // Arrange
    for (int i = 0; i < BUFFER_SIZE; i++) {
        averageWrite(buffer, entry + i);
    }

    // Act & Assert
    for (int i = 0; i < BUFFER_SIZE; i++) {
        TEST_ASSERT_EQUAL(entry + i, averageRead(buffer));
    }
    
    // Read again to check wrap-around
    TEST_ASSERT_EQUAL(entry, averageRead(buffer));
}

void test_free_buffer(void)
{
    // Act
    averageFree(&buffer);

    // Assert
    TEST_ASSERT_NULL(buffer);
}

void test_create_multiple_buffers(void)
{
    // Arrange
    average_t* buffer2 = averageInit(BUFFER_SIZE);
    
    // Act
    averageWrite(buffer, entry);
    averageWrite(buffer2, entry + 1);

    // Assert
    TEST_ASSERT_EQUAL(entry, averageRead(buffer));
    TEST_ASSERT_EQUAL(entry + 1, averageRead(buffer2));

    // Free buffers
    averageFree(&buffer);
    averageFree(&buffer2);
}