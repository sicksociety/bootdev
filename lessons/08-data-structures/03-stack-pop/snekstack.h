#ifndef SNEKSTACK_H
#define SNEKSTACK_H

#include <stddef.h>

typedef struct Stack {
    size_t count;
    size_t capacity;
    void** data;
} my_stack_t;

my_stack_t* stack_new(size_t capacity);
void stack_push(my_stack_t* stack, void* obj);

// TODO: Implement this function
// Pops and returns the top element from the stack
// Returns NULL if the stack is empty
void* stack_pop(my_stack_t* stack);

#endif
