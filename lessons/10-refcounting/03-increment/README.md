# Incrementing Reference Count

## Learning Objective

Learn how to increment an object's reference count when creating new references.

## Concept Explanation

When you create a new reference to an object, you need to increment its reference count. This tells the memory manager that there's one more pointer keeping this object alive.

```c
void refcount_inc(snek_object_t *obj) {
    if (obj == NULL) return;  // Safety check
    obj->refcount++;
}
```

### When to Increment

You increment the refcount when:

1. Storing an object in a data structure (array, vector)
2. Passing an object to a function that keeps a reference
3. Assigning an object to a new variable that outlives the current scope

```c
// Example: Adding to an array
void array_add(array_t *arr, object_t *obj) {
    arr->items[arr->count++] = obj;
    refcount_inc(obj);  // Array now holds a reference
}
```

### NULL Safety

Always check for NULL before incrementing. It's common to pass NULL objects around, and dereferencing NULL would crash:

```c
void refcount_inc(snek_object_t *obj) {
    if (obj == NULL) return;  // Do nothing for NULL
    obj->refcount++;
}
```

## Your Task

1. Open `snekobject.c`
2. Implement the `refcount_inc` function
3. Handle NULL objects safely (just return without doing anything)
4. Run the tests to verify

## Files to Modify

- `snekobject.c` - Implement refcount_inc function

## Hints

- Check for NULL first
- Simply increment `obj->refcount`
- The function returns void - no return value needed
