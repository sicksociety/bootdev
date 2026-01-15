# Mark and Sweep Algorithm

## Learning Objective

Understand the mark-and-sweep garbage collection algorithm and add the `is_marked` field to track object reachability.

## Concept Explanation

### The Algorithm

Mark-and-sweep has two phases:

1. **Mark Phase**: Starting from roots (frame references), mark all reachable objects
2. **Sweep Phase**: Iterate through all objects, free unmarked ones

### Adding the Mark Field

Each object needs a boolean to track if it's been marked:

```c
typedef struct SnekObject {
    bool is_marked;        // NEW: for garbage collection
    snek_object_kind_t kind;
    snek_object_data_t data;
} snek_object_t;
```

### Initial State

When objects are created, `is_marked` should be `false`:

```c
snek_object_t *_new_snek_object(vm_t *vm) {
    snek_object_t *obj = boot_calloc(1, sizeof(snek_object_t));
    // boot_calloc zeros memory, so is_marked = false
    vm_track_object(vm, obj);
    return obj;
}
```

### The GC Cycle

```
1. Create objects (is_marked = false)
2. Reference some objects from frames
3. Run GC:
   a. Mark: Set is_marked = true for reachable objects
   b. Sweep: Free objects where is_marked = false
   c. Reset: Set is_marked = false for survivors
4. Repeat
```

### Why Reset After Sweep?

After sweeping, we reset `is_marked` to `false` for surviving objects. This prepares them for the next GC cycle.

```c
void sweep(vm_t *vm) {
    for (int i = 0; i < vm->objects->count; i++) {
        snek_object_t *obj = vm->objects->data[i];
        if (obj->is_marked) {
            obj->is_marked = false;  // Reset for next cycle
        } else {
            snek_object_free(obj);
            vm->objects->data[i] = NULL;
        }
    }
    stack_remove_nulls(vm->objects);
}
```

## Your Task

This lesson introduces the `is_marked` field. The tests verify that:
1. The field exists on snek_object_t
2. New objects have `is_marked = false`

1. Review `snekobject.h` to see the new `is_marked` field
2. Run the tests to verify the field works correctly

## Files to Review

- `snekobject.h` - Note the new `is_marked` field
- `sneknew.c` - Objects start with is_marked = false (via calloc)

## Hints

- `boot_calloc` zeros memory, so `is_marked` starts as `false`
- No implementation needed - just understand the structure
- The next lessons will implement mark and sweep functions
