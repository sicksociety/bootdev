#include <stdlib.h>
#include "bootlib.h"
#include "snekstack.h"

void stack_free(my_stack_t* stack) {
    // TODO: Implement this function
    // 1. Check if stack is NULL - if so, return early
    // 2. If stack->data is not NULL, free it with boot_free
    // 3. Free the stack struct with boot_free
}

// don't touch below this line

void* stack_pop(my_stack_t* stack) {
    if (stack->count == 0) {
        return NULL;
    }

    stack->count--;
    return stack->data[stack->count];
}

void stack_push(my_stack_t* stack, void* obj) {
    if (stack->count >= stack->capacity) {
        void** data = boot_realloc(stack->data, sizeof(void*) * stack->capacity * 2);
        if (data == NULL) return;
        stack->data = data;
        stack->capacity *= 2;
    }

    stack->data[stack->count] = obj;
    stack->count++;
}

my_stack_t* stack_new(size_t capacity) {
    my_stack_t* stack = boot_malloc(sizeof(my_stack_t));
    if (stack == NULL) {
        return NULL;
    }

    stack->count = 0;
    stack->capacity = capacity;
    stack->data = boot_malloc(stack->capacity * sizeof(void*));
    if (stack->data == NULL) {
        boot_free(stack);
        return NULL;
    }

    return stack;
}
