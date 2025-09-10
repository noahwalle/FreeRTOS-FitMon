#include "unity.h"
#include "stack.h"
#include <stdlib.h>


#define TEST_VALUE 2
#define FIRST_INDEX 0
#define PUSH_COUNT 2
#define STACK_COUNT 2
static stack_t* stack;

void setUp(void)
{
    // Arrange
    stack = stack_create(DEFAULT_STACK_SIZE_LIMIT);
}

void tearDown(void)
{
    free(stack);
    stack = NULL;
}

void test_when_stack_created_then_size_is_zero(void)
{
    // Assert
    TEST_ASSERT_EQUAL(0, stack_get_size(stack));
}

// This test is commented out because the stack struct is initialised in the c file
// and the size limit is not set in the header file.
// void test_when_stack_created_size_limit_is_correct(void) {
    
//     // Assert
//     TEST_ASSERT_EQUAL(stack->max_size, DEFAULT_STACK_SIZE_LIMIT);
// }

void test_given_stack_when_pushed_once_then_size_is_one(void)
{
    // Act
    stack_push(stack, TEST_VALUE);

    // Assert
    TEST_ASSERT_EQUAL(1, stack_get_size(stack));
}

void test_given_pushed_when_popped_then_returns_value(void)
{
    // Act
    stack_push(stack, TEST_VALUE);

    // Assert
    TEST_ASSERT_EQUAL(TEST_VALUE, stack_pop(stack));
}

void test_given_pushed_when_popped_then_size_is_zero(void)
{
    // Act
    stack_push(stack, TEST_VALUE);
    stack_pop(stack);

    // Assert
    TEST_ASSERT_EQUAL(0, stack_get_size(stack));
}

void test_given_pushed_when_peeked_then_returns_value(void)
{
    // Act
    stack_push(stack, TEST_VALUE);

    // Assert
    TEST_ASSERT_EQUAL(TEST_VALUE, stack_peek(stack, FIRST_INDEX));
}

void test_given_pushed_and_peeked_when_popped_then_returns_value(void)
{
    // Act
    stack_push(stack, TEST_VALUE);
    stack_peek(stack, FIRST_INDEX);

    // Assert
    TEST_ASSERT_EQUAL(TEST_VALUE, stack_pop(stack));
}

void test_given_multiple_pushes_then_stack_size_matches(void)
{
    // Act
    for (int i = 0; i < PUSH_COUNT; i++) {
        stack_push(stack, TEST_VALUE);
    }

    // Assert
    TEST_ASSERT_EQUAL(PUSH_COUNT, stack_get_size(stack));
}

void test_given_multiple_pushes_when_same_pop_amount_then_elements_pop_in_order(void)
{
    // Arrange
    uint32_t list[PUSH_COUNT];
    uint32_t listOut[PUSH_COUNT];
    for(uint8_t i = 0; i < PUSH_COUNT; i++) {
        list[i] = i;
        stack_push(stack, list[i]);
    }
    
    // Act
    for (int8_t i = PUSH_COUNT-1; i >= 0; i--) {
        listOut[i] = stack_pop(stack);
    }

    // Assert
    TEST_ASSERT_EQUAL_UINT32_ARRAY(list,listOut,PUSH_COUNT);
}

void test_given_multiple_stacks_with_different_data_then_stacks_store_different_vlaues(void)
{
    // Arrange
    stack_t* stacks[STACK_COUNT];
    uint32_t list[STACK_COUNT];
    uint32_t listOut[STACK_COUNT];
    for (uint8_t i = 0; i < STACK_COUNT; i++) {
        stacks[i] = stack_create(DEFAULT_STACK_SIZE_LIMIT);
        list[i] = i;
        stack_push(stacks[i], list[i]);
    }

    // Act
    for (uint8_t i = 0; i < STACK_COUNT; i++) {
        listOut[i] = stack_pop(stacks[i]);
    }

    // Assert
    TEST_ASSERT_EQUAL_UINT32_ARRAY(list,listOut,STACK_COUNT);
}

void test_given_stack_freed_then_pointer_null(void)
{

    // Act
    stack_free(&stack);

    // Assert
    TEST_ASSERT_NULL(stack);
}