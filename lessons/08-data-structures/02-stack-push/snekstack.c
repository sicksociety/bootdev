#include <stdlib.h>
#include "bootlib.h"
#include "snekstack.h"

void stack_push(my_stack_t* stack, void* obj) {
    // TODO: Implement this function
    // 1. Check if stack is full (count >= capacity)
    // 2. If full, use boot_realloc to double the capacity
    //    - boot_realloc(stack->data, sizeof(void*) * stack->capacity * 2)
    //    - If realloc fails (returns NULL), return early
    //    - Update stack->data and stack->capacity
    // 3. Add obj at stack->data[stack->count]
    // 4. Increment stack->count
}

// don't touch below this line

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
