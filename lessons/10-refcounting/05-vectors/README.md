# Vector Reference Counting

## Learning Objective

Learn how to handle reference counting for composite objects like vectors that contain references to other objects.

## Concept Explanation

A `snek_vector3` contains three pointers to other snek objects (x, y, z components). When we create a vector, we need to increment the refcount of each component because the vector now holds a reference to them.

```c
snek_object_t *new_snek_vector3(snek_object_t *x, snek_object_t *y, snek_object_t *z) {
    // ... create vector object ...
    
    // The vector now references x, y, z - increment their refcounts!
    refcount_inc(x);
    refcount_inc(y);
    refcount_inc(z);
    
    return obj;
}
```

### Why Increment on Creation?

Consider this scenario:

```c
snek_object_t *x = new_snek_integer(1);  // x.refcount = 1
snek_object_t *vec = new_snek_vector3(x, x, x);  // x.refcount = 4

// If we decrement x's original reference...
refcount_dec(x);  // x.refcount = 3

// x is still alive because vec holds 3 references to it!
```

### Freeing Vectors

When a vector is freed, we must decrement the refcount of its components:

```c
void refcount_free(snek_object_t *obj) {
    switch (obj->kind) {
        case VECTOR3:
            refcount_dec(obj->data.v_vector3.x);
            refcount_dec(obj->data.v_vector3.y);
            refcount_dec(obj->data.v_vector3.z);
            break;
        // ... other cases ...
    }
    boot_free(obj);
}
```

This ensures that when the vector is freed, its components are also freed (if no other references exist).

## Your Task

1. Open `snekobject.c`
2. Modify `new_snek_vector3` to increment refcounts of x, y, z
3. Modify `refcount_free` to decrement refcounts of vector components
4. Run the tests to verify

## Files to Modify

- `snekobject.c` - Update new_snek_vector3 and refcount_free

## Hints

- Call `refcount_inc` on x, y, z after creating the vector
- In `refcount_free`, handle the VECTOR3 case before freeing the object
- Remember: decrementing a component's refcount might trigger its own free
