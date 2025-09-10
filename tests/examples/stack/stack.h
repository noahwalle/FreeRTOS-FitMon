#ifndef STACK_H_
#define STACK_H_

// *******************************************************
// 
// stack.h
//
// ENCE464 lab 2 - Stack TDD exercise
// 
// *******************************************************

#include <stdint.h>

#define DEFAULT_STACK_SIZE_LIMIT 10

typedef struct stack stack_t;

stack_t* stack_create(uint8_t size_limit);
uint8_t stack_get_size(stack_t* stack);
void stack_push(stack_t* stack, uint32_t item);
uint32_t stack_pop(stack_t* stack);
uint32_t stack_peek(stack_t* stack, int index);
void stack_free(stack_t** stack);

#endif /*STACK_H_*/
