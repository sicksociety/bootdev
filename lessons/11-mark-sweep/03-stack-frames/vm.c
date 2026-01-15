#include "bootlib.h"
#include "vm.h"

// TODO: Implement vm_frame_push
// Push a frame onto the VM's frames stack

void vm_frame_push(vm_t *vm, frame_t *frame) {
    // Your implementation here
}

// TODO: Implement vm_new_frame
// 1. Allocate a new frame_t using boot_malloc
// 2. Create its references stack using stack_new(8)
// 3. Push it onto vm->frames using vm_frame_push
// 4. Return the frame

frame_t *vm_new_frame(vm_t *vm) {
    // Your implementation here
    return NULL;
}

// TODO: Implement frame_free
// 1. Free the references stack using stack_free
// 2. Free the frame itself using boot_free

void frame_free(frame_t *frame) {
    // Your implementation here
}

// don't touch below this line

vm_t *vm_new(void) {
    vm_t *vm = boot_malloc(sizeof(vm_t));
    if (vm == NULL) return NULL;

    vm->frames = stack_new(8);
    vm->objects = stack_new(8);
    return vm;
}

void vm_free(vm_t *vm) {
    if (vm == NULL) return;

    for (size_t i = 0; i < vm->frames->count; i++) {
        frame_free(vm->frames->data[i]);
    }
    stack_free(vm->frames);
    stack_free(vm->objects);
    boot_free(vm);
}
