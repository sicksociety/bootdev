#ifndef SNEKSTACK_H
#define SNEKSTACK_H

#include <stddef.h>

typedef struct Stack {
    size_t count;
    size_t capacity;
    void** data;
} my_stack_t;

my_stack_t* stack_new(size_t capacity);

// TODO: Implement this function
// Pushes an element onto the stack
// If stack is full, doubles the capacity using boot_realloc
void stack_push(my_stack_t* stack, void* obj);

#endif
