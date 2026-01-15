#include "bootlib.h"
#include "vm.h"

// TODO: Implement vm_new
// 1. Allocate memory for the VM struct using boot_malloc
// 2. Create the frames stack with capacity 8 using stack_new
// 3. Create the objects stack with capacity 8 using stack_new
// 4. Return the VM pointer (or NULL if allocation failed)

vm_t *vm_new(void) {
    // Your implementation here
    return NULL;
}

// TODO: Implement vm_free
// 1. Free the frames stack using stack_free
// 2. Free the objects stack using stack_free
// 3. Free the VM struct using boot_free

void vm_free(vm_t *vm) {
    // Your implementation here
}
