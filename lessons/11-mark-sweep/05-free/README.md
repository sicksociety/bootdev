# Freeing Objects

## Learning Objective

Learn how to properly free snek objects and integrate object cleanup into the VM's free function.

## Concept Explanation

### Object-Specific Cleanup

Different object types need different cleanup:

```c
void snek_object_free(snek_object_t *obj) {
    switch (obj->kind) {
        case INTEGER:
        case FLOAT:
            // No extra cleanup needed
            break;
        case STRING:
            boot_free(obj->data.v_string);  // Free the string data
            break;
        case VECTOR3:
            // Don't free components - they're separate objects
            break;
        case ARRAY:
            boot_free(obj->data.v_array.elements);  // Free the array
            break;
    }
    boot_free(obj);  // Free the object itself
}
```

### Why Not Free Vector/Array Contents?

In mark-and-sweep, we don't recursively free contained objects because:
1. They're tracked separately in vm->objects
2. They might be referenced elsewhere
3. The sweep phase will free them if unreachable

### VM Cleanup

When the VM is freed, we need to free all tracked objects:

```c
void vm_free(vm_t *vm) {
    // Free all frames
    for (int i = 0; i < vm->frames->count; i++) {
        frame_free(vm->frames->data[i]);
    }
    stack_free(vm->frames);

    // Free all objects
    for (int i = 0; i < vm->objects->count; i++) {
        snek_object_free(vm->objects->data[i]);
    }
    stack_free(vm->objects);

    boot_free(vm);
}
```

## Your Task

1. Open `snekobject.c`
2. Implement `snek_object_free()`:
   - Handle each object kind appropriately
   - Free string data for STRING objects
   - Free elements array for ARRAY objects
   - Always free the object itself at the end
3. Run the tests to verify

## Files to Modify

- `snekobject.c` - Implement snek_object_free

## Hints

- INTEGER and FLOAT need no special cleanup
- STRING needs `boot_free(obj->data.v_string)`
- VECTOR3 doesn't free its components (they're separate objects)
- ARRAY needs `boot_free(obj->data.v_array.elements)`
- Always end with `boot_free(obj)`
