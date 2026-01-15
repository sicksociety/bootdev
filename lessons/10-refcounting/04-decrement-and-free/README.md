# Decrementing Reference Count and Freeing

## Learning Objective

Learn how to decrement an object's reference count and automatically free memory when the count reaches zero.

## Concept Explanation

When a reference to an object is removed, we decrement its reference count. If the count reaches zero, no one is using the object anymore, so we free it.

```c
void refcount_dec(snek_object_t *obj) {
    if (obj == NULL) return;
    obj->refcount--;
    if (obj->refcount == 0) {
        refcount_free(obj);  // No more references, free it!
    }
}
```

### The Free Function

Different object types need different cleanup:

```c
void refcount_free(snek_object_t *obj) {
    if (obj == NULL) return;
    
    switch (obj->kind) {
        case INTEGER:
        case FLOAT:
            // Just free the object itself
            break;
        case STRING:
            // Free the string data first, then the object
            boot_free(obj->data.v_string);
            break;
        // ... handle other types
    }
    
    boot_free(obj);  // Free the object struct
}
```

### Why Check for Zero?

```c
snek_object_t *obj = new_snek_integer(42);  // refcount = 1
refcount_inc(obj);                           // refcount = 2
refcount_dec(obj);                           // refcount = 1 (still alive!)
refcount_dec(obj);                           // refcount = 0 -> FREE!
```

The object is only freed when ALL references are gone.

## Your Task

1. Open `snekobject.c`
2. Implement `refcount_dec`:
   - Return early if obj is NULL
   - Decrement refcount
   - If refcount reaches 0, call `refcount_free`
3. Implement `refcount_free`:
   - Return early if obj is NULL
   - For INTEGER/FLOAT: just free the object
   - For STRING: free the string data, then the object
4. Run the tests to verify

## Files to Modify

- `snekobject.c` - Implement refcount_dec and refcount_free

## Hints

- Use `boot_free` for memory deallocation (for tracking)
- STRING objects have dynamically allocated string data
- INTEGER and FLOAT only need the object itself freed
- Check `obj->kind` to determine the object type
