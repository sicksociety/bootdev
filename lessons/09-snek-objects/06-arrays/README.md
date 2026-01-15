# Lesson 09-06: Array Objects

## Learning Objective

Implement dynamic arrays that can hold any number of snek objects, using a pointer-to-pointer pattern.

## Concept Explanation

Arrays store a dynamic collection of snek object references:

```c
typedef struct SnekArray {
    size_t size;              // Number of elements
    snek_object_t **elements; // Array of pointers to objects
} snek_array_t;
```

### Pointer to Pointer

`snek_object_t **elements` is a pointer to an array of pointers:

```
elements ──► ┌─────────┐
             │ ptr[0] ─┼──► snek_object_t
             │ ptr[1] ─┼──► snek_object_t
             │ ptr[2] ─┼──► snek_object_t
             └─────────┘
```

### Using calloc

We use `boot_calloc` instead of `boot_malloc` to initialize all pointers to NULL:

```c
// Allocate array of 'size' pointers, all initialized to NULL
snek_object_t **arr = boot_calloc(size, sizeof(snek_object_t *));
```

This is important because:
- We can check if a slot is empty by testing for NULL
- Uninitialized pointers would contain garbage values

### Memory Layout

```
snek_object_t (ARRAY)     elements array
┌──────────────────┐     ┌─────────────┐
│ kind: ARRAY      │     │ NULL        │
│ data.v_array:    │     │ NULL        │
│   size: 3        │     │ NULL        │
│   elements ──────┼────►└─────────────┘
└──────────────────┘
```

## Your Task

Implement `new_snek_array(size_t size)` that:

1. Allocates a new `snek_object_t` using `boot_malloc`
2. Allocates an array of `size` pointers using `boot_calloc`
3. If any allocation fails, clean up and return `NULL`
4. Sets `kind` to `ARRAY`
5. Sets `data.v_array.size` and `data.v_array.elements`
6. Returns the pointer to the new object

## Files to Modify

- `snekobject.c` - Implement new_snek_array function

## Hints

- Use `boot_calloc(size, sizeof(snek_object_t *))` for the elements array
- If calloc fails, free the object before returning NULL
- Use compound literal: `(snek_array_t){ .size = size, .elements = arr }`
