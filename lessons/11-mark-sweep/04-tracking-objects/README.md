# Tracking Objects

## Learning Objective

Learn how to track all allocated objects in the VM so the garbage collector knows what exists.

## Concept Explanation

### Why Track Objects?

For mark-and-sweep to work, the VM needs to know about **every** allocated object. During the sweep phase, we iterate through all objects and free the unmarked ones.

### The Objects Stack

The VM maintains a stack of all allocated objects:

```c
typedef struct VirtualMachine {
    my_stack_t *frames;   // Stack frames
    my_stack_t *objects;  // ALL allocated objects
} vm_t;
```

### Tracking on Creation

Every time we create a new snek object, we must register it with the VM:

```c
snek_object_t *_new_snek_object(vm_t *vm) {
    snek_object_t *obj = boot_calloc(1, sizeof(snek_object_t));
    if (obj == NULL) return NULL;

    vm_track_object(vm, obj);  // Register with VM!

    return obj;
}
```

### Updated Object Creation

Now all object creation functions need the VM:

```c
// Before (reference counting)
snek_object_t *new_snek_integer(int value);

// After (mark-and-sweep)
snek_object_t *new_snek_integer(vm_t *vm, int value);
```

### The Tracking Function

```c
void vm_track_object(vm_t *vm, snek_object_t *obj) {
    stack_push(vm->objects, obj);
}
```

Simple! Just push the object onto the VM's objects stack.

## Your Task

1. Open `vm.c`
2. Implement `vm_track_object()`:
   - Push the object onto vm->objects
3. Open `sneknew.c`
4. Implement `_new_snek_object()`:
   - Allocate the object with boot_calloc
   - Track it with vm_track_object
   - Return the object
5. Run the tests to verify

## Files to Modify

- `vm.c` - Implement vm_track_object
- `sneknew.c` - Implement _new_snek_object

## Hints

- Use `stack_push(vm->objects, obj)` to track the object
- Use `boot_calloc(1, sizeof(snek_object_t))` to allocate
- Check for NULL after allocation
- The other new_snek_* functions are already implemented for you
