# Lesson 09-04: String Objects

## Learning Objective

Implement string objects that own their own copy of the string data, requiring careful memory management.

## Concept Explanation

Strings are more complex than integers or floats because:

1. They have variable length
2. We need to **copy** the string data (not just store a pointer)
3. We need to allocate memory for both the object AND the string

### Why Copy the String?

If we just store the pointer:

```c
// BAD: Just storing the pointer
obj->data.v_string = value;  // What if 'value' gets freed?
```

The original string might be freed or modified, corrupting our object. Instead, we make our own copy:

```c
// GOOD: Copy the string
size_t len = strlen(value);
char *copy = boot_malloc(len + 1);  // +1 for null terminator
strcpy(copy, value);
obj->data.v_string = copy;
```

### Memory Layout

```
snek_object_t          string data
┌──────────────┐      ┌─────────────────┐
│ kind: STRING │      │ H e l l o \0    │
│ data.v_string├─────►│                 │
└──────────────┘      └─────────────────┘
```

### Two Allocations = Two Frees

When freeing a string object, you must free both:
1. The string data (`obj->data.v_string`)
2. The object itself (`obj`)

## Your Task

Implement `new_snek_string(char *value)` that:

1. Allocates a new `snek_object_t` using `boot_malloc`
2. Allocates memory for the string copy (length + 1 for null terminator)
3. Copies the string using `strcpy`
4. Sets `kind` to `STRING`
5. Returns `NULL` if any allocation fails (and cleans up partial allocations)

## Files to Modify

- `snekobject.c` - Implement new_snek_string function

## Hints

- Use `strlen()` to get the string length
- Allocate `strlen(value) + 1` bytes for the copy
- If the string allocation fails, free the object before returning NULL
- Use `strcpy()` to copy the string
