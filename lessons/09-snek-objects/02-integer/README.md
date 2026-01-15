# Lesson 09-02: Integer Objects

## Learning Objective

Implement a constructor function that allocates and initializes a snek integer object on the heap.

## Concept Explanation

Instead of manually allocating and initializing objects, we create **constructor functions** that handle this for us:

```c
snek_object_t *new_snek_integer(int value) {
    // 1. Allocate memory for the object
    // 2. Set the kind to INTEGER
    // 3. Store the value in data.v_int
    // 4. Return the pointer
}
```

### Memory Allocation Pattern

```c
snek_object_t *obj = malloc(sizeof(snek_object_t));
if (obj == NULL) return NULL;  // Always check for allocation failure
```

### Why Constructor Functions?

- **Encapsulation**: Hide allocation details from users
- **Consistency**: Ensure objects are always properly initialized
- **Error handling**: Centralize NULL checks

## Your Task

Implement `new_snek_integer(int value)` that:

1. Allocates a new `snek_object_t` on the heap
2. Returns `NULL` if allocation fails
3. Sets `kind` to `INTEGER`
4. Sets `data.v_int` to the provided value
5. Returns the pointer to the new object

## Files to Modify

- `snekobject.c` - Implement new_snek_integer function

## Hints

- Use `malloc(sizeof(snek_object_t))` to allocate
- Always check if malloc returns NULL
- The caller is responsible for freeing the memory later
