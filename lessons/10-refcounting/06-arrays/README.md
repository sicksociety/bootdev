# Array Reference Counting

## Learning Objective

Learn how to handle reference counting for arrays, including proper refcount management when setting and overwriting elements.

## Concept Explanation

Arrays are more complex than vectors because elements can be added and replaced dynamically. We need to:

1. Increment refcount when adding an element
2. Decrement refcount when overwriting an element
3. Decrement all element refcounts when freeing the array

### Setting Array Elements

```c
bool snek_array_set(snek_object_t *array, size_t index, snek_object_t *value) {
    // ... validation ...
    
    // If there's an existing element, decrement its refcount
    if (array->data.v_array.elements[index] != NULL) {
        refcount_dec(array->data.v_array.elements[index]);
    }
    
    // Set the new element and increment its refcount
    array->data.v_array.elements[index] = value;
    refcount_inc(value);
    
    return true;
}
```

### Why Decrement on Overwrite?

```c
snek_object_t *arr = new_snek_array(2);
snek_object_t *foo = new_snek_integer(1);  // foo.refcount = 1
snek_object_t *bar = new_snek_integer(2);  // bar.refcount = 1

snek_array_set(arr, 0, foo);  // foo.refcount = 2
snek_array_set(arr, 0, bar);  // foo.refcount = 1, bar.refcount = 2

// foo was replaced, so its refcount was decremented
// bar is now in the array, so its refcount was incremented
```

### Freeing Arrays

When freeing an array, we must:
1. Decrement refcount of all elements
2. Free the elements array itself
3. Free the array object

```c
case ARRAY:
    for (size_t i = 0; i < obj->data.v_array.size; i++) {
        refcount_dec(obj->data.v_array.elements[i]);
    }
    boot_free(obj->data.v_array.elements);
    break;
```

## Your Task

1. Open `snekobject.c`
2. Modify `snek_array_set` to:
   - Decrement refcount of existing element (if any)
   - Increment refcount of new element
3. Modify `refcount_free` to handle ARRAY:
   - Decrement refcount of all elements
   - Free the elements array
4. Run the tests to verify

## Files to Modify

- `snekobject.c` - Update snek_array_set and refcount_free

## Hints

- Check if `elements[index]` is NULL before decrementing
- `refcount_dec(NULL)` is safe (does nothing), but checking is clearer
- Don't forget to free the elements array with `boot_free`
