# Lesson 09-03: Float Objects

## Learning Objective

Extend the snek object system to support floating-point numbers by adding a new type to the enum and union.

## Concept Explanation

To add a new type to our object system, we need to:

1. Add a new value to the `SnekObjectKind` enum
2. Add a new field to the `SnekObjectData` union
3. Create a constructor function for the new type

### Extending the Enum

```c
typedef enum SnekObjectKind {
    INTEGER,
    FLOAT,    // New type!
} snek_object_kind_t;
```

### Extending the Union

```c
typedef union SnekObjectData {
    int v_int;
    float v_float;  // New field!
} snek_object_data_t;
```

### Memory Tracking

This lesson introduces `bootlib` for memory tracking. Use `boot_malloc` and `boot_free` instead of `malloc` and `free`:

```c
#include "bootlib.h"

snek_object_t *obj = boot_malloc(sizeof(snek_object_t));
// ... use obj ...
boot_free(obj);
assert(boot_all_freed());  // Verify no memory leaks
```

## Your Task

Implement `new_snek_float(float value)` that:

1. Allocates a new `snek_object_t` using `boot_malloc`
2. Returns `NULL` if allocation fails
3. Sets `kind` to `FLOAT`
4. Sets `data.v_float` to the provided value
5. Returns the pointer to the new object

## Files to Modify

- `snekobject.c` - Implement new_snek_float function

## Hints

- The pattern is identical to new_snek_integer, just with FLOAT and v_float
- Use boot_malloc instead of malloc for memory tracking
