# Lesson 09-07: Array Get and Set

## Learning Objective

Implement safe accessor functions for arrays that validate inputs and handle edge cases.

## Concept Explanation

Direct array access is dangerous - we need functions that check bounds and types:

```c
// Set an element at index
bool snek_array_set(snek_object_t *array, size_t index, snek_object_t *value);

// Get an element at index
snek_object_t *snek_array_get(snek_object_t *array, size_t index);
```

### Defensive Programming

Both functions must validate:

1. **NULL checks**: Is the array or value NULL?
2. **Type check**: Is the object actually an ARRAY?
3. **Bounds check**: Is the index within the array size?

```c
bool snek_array_set(snek_object_t *array, size_t index, snek_object_t *value) {
    if (array == NULL || value == NULL) return false;
    if (array->kind != ARRAY) return false;
    if (index >= array->data.v_array.size) return false;
    
    array->data.v_array.elements[index] = value;
    return true;
}
```

### Return Values

- `snek_array_set` returns `bool`: `true` on success, `false` on failure
- `snek_array_get` returns `snek_object_t *`: the element or `NULL` on failure

### Heterogeneous Arrays

Like Python lists, snek arrays can hold different types:

```c
snek_object_t *arr = new_snek_array(2);
snek_array_set(arr, 0, new_snek_string("hello"));
snek_array_set(arr, 1, new_snek_integer(42));
```

## Your Task

Implement both functions:

### snek_array_set
1. Return `false` if array or value is NULL
2. Return `false` if array is not an ARRAY type
3. Return `false` if index >= size
4. Set the element and return `true`

### snek_array_get
1. Return `NULL` if array is NULL
2. Return `NULL` if array is not an ARRAY type
3. Return `NULL` if index >= size
4. Return the element at the index

## Files to Modify

- `snekobject.c` - Implement snek_array_set and snek_array_get

## Hints

- Check conditions in order: NULL, type, bounds
- For set, store the pointer directly (no copying)
- For get, return the pointer directly
