# The Sweep Phase

## Learning Objective

Implement the sweep phase of garbage collection, which frees all unmarked objects and resets marks for the next cycle.

## Concept Explanation

### What is Sweeping?

After mark and trace, we know which objects are reachable (marked). The sweep phase:
1. Frees all unmarked objects (garbage)
2. Resets marks on surviving objects for the next GC cycle
3. Removes freed objects from the VM's tracking list

### The Sweep Algorithm

```c
void sweep(vm_t *vm) {
    for (int i = 0; i < vm->objects->count; i++) {
        snek_object_t *obj = vm->objects->data[i];
        
        if (obj->is_marked) {
            // Object is reachable - keep it, reset mark
            obj->is_marked = false;
        } else {
            // Object is garbage - free it
            snek_object_free(obj);
            vm->objects->data[i] = NULL;
        }
    }
    
    // Remove NULL entries from the objects list
    stack_remove_nulls(vm->objects);
}
```

### The Complete GC Cycle

```c
void vm_collect_garbage(vm_t *vm) {
    mark(vm);   // Mark roots
    trace(vm);  // Trace references
    sweep(vm);  // Free garbage
}
```

### Why Reset Marks?

After sweeping, we reset `is_marked = false` for surviving objects. This prepares them for the next GC cycle. Without this, all objects would appear "marked" and nothing would ever be collected!

### Frame Popping

In a real VM, frames are popped when functions return:

```c
frame_t *vm_frame_pop(vm_t *vm) {
    return stack_pop(vm->frames);
}
```

When a frame is popped, its references are no longer roots. The next GC cycle will collect any objects that were only reachable from that frame.

## Your Task

1. Open `vm.c`
2. Implement `sweep()`:
   - Iterate through all objects
   - Free unmarked objects, set their slot to NULL
   - Reset is_marked to false for marked objects
   - Call stack_remove_nulls to compact the list
3. Implement `vm_collect_garbage()`:
   - Call mark, trace, then sweep
4. Implement `vm_frame_pop()`:
   - Pop and return the top frame
5. Run the tests to verify

## Files to Modify

- `vm.c` - Implement sweep, vm_collect_garbage, and vm_frame_pop

## Hints

- Use `snek_object_free()` to free objects
- Set `vm->objects->data[i] = NULL` after freeing
- `stack_remove_nulls()` compacts the array
- Don't forget to reset `is_marked = false` for survivors
