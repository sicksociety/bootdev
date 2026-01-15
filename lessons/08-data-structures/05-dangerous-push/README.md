# Lesson 08-05: Dangerous Push (Type Punning)

## Learning Objective

Understand the dangers and uses of storing different types in a void pointer stack, including raw integers cast to pointers.

## Concept Explanation

Since our stack stores `void*` pointers, we can technically store anything that fits in a pointer - including raw integers! This is called "type punning" and it's dangerous but sometimes useful.

### Storing Raw Integers as Pointers

On most systems, a pointer is 8 bytes (64-bit) or 4 bytes (32-bit). An integer can fit in that space:

```c
// Store an integer directly as a "pointer"
stack_push(s, (void*)1337);

// Later, cast it back
int value = (int)s->data[0];  // value == 1337
```

### Why Is This Dangerous?

1. **No type safety**: The compiler can't help you
2. **Platform-dependent**: Pointer sizes vary
3. **Easy to confuse**: Is `data[i]` a pointer or an integer?

### Mixing Types

You can mix actual pointers and raw integers in the same stack:

```c
// Push a raw integer
stack_push(s, (void*)1337);

// Push an actual pointer
int* ptr = malloc(sizeof(int));
*ptr = 1024;
stack_push(s, ptr);

// Now data[0] is a raw int, data[1] is a real pointer
// You must remember which is which!
```

### When Is This Used?

- Performance-critical code avoiding allocations
- Interfacing with C libraries
- Tagged pointers (using low bits for type info)

## Your Task

1. Open `exercise.c`
2. Implement `scary_double_push()`:
   - Push the raw integer `1337` cast to `void*`
   - Allocate an `int*`, set it to `1024`, and push it

## Files to Modify

- `exercise.c` - Implement the function (stub provided)

## Expected Behavior

```c
my_stack_t* s = stack_new(2);
scary_double_push(s);

// s->data[0] contains (void*)1337 (raw integer)
// s->data[1] contains a pointer to an int with value 1024

int raw = (int)s->data[0];      // raw == 1337
int* ptr = s->data[1];          // *ptr == 1024
```

## Hints

- Cast integers to void* with `(void*)1337`
- Use `malloc(sizeof(int))` for the pointer
- Remember to check malloc's return value
- The caller is responsible for freeing the allocated pointer
