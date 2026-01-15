#include <stdlib.h>
#include "bootlib.h"
#include "snekstack.h"

my_stack_t* stack_new(size_t capacity) {
    // TODO: Implement this function
    // 1. Allocate memory for my_stack_t using boot_malloc
    // 2. If allocation fails, return NULL
    // 3. Initialize count to 0
    // 4. Set capacity to the parameter value
    // 5. Allocate data array: boot_malloc(sizeof(void*) * capacity)
    // 6. If data allocation fails, free the stack and return NULL
    // 7. Return the stack
    return NULL;
}
