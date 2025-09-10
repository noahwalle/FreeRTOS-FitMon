// *******************************************************
// 
// stack.c
//
// ENCE464 lab 2 - Stack TDD exercise
// 
// *******************************************************

#include "stack.h"
#include <stdlib.h>

typedef struct stack {
    uint8_t stack_size;
    uint8_t max_size;
    uint32_t list[DEFAULT_STACK_SIZE_LIMIT];
} stack_t;

stack_t* stack_create(uint8_t size_limit)
{
    stack_t* stack = malloc(sizeof(stack_t));
    stack->stack_size = 0;
    stack->max_size = size_limit;
    return stack;
}

uint8_t stack_get_size(stack_t* stack)
{
    return stack->stack_size;
}

void stack_push(stack_t* stack, uint32_t item)
{
    stack->list[stack->stack_size] = item;
    stack->stack_size++;
}

uint32_t stack_pop(stack_t* stack)
{
    return stack->list[--stack->stack_size];
}

uint32_t stack_peek(stack_t* stack, int index)
{
    return stack->list[stack->stack_size-1];
}


void stack_free(stack_t** adr)
{
    free(*adr);
    *adr = NULL;
}