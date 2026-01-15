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
void* stack_pop(my_stack_t* stack);

// TODO: Implement this function
// Frees all memory associated with the stack
// Must free both the data array and the stack struct
void stack_free(my_stack_t* stack);

#endif
