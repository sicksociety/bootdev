#pragma once

#include <stddef.h>

typedef struct Stack {
    size_t count;
    size_t capacity;
    void** data;
} my_stack_t;

my_stack_t* stack_new(size_t capacity);
