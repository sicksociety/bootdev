# Lesson 07-02: Array of Pointers

## Learning Objective

Understand how to create and use arrays of pointers, particularly for managing collections of dynamically allocated structures.

## Concept Explanation

An array of pointers is a powerful pattern in C that allows you to:
- Store references to multiple objects
- Manage collections of dynamically allocated data
- Create flexible data structures like arrays of strings or arrays of structs

### Syntax

```c
// Array of pointers to integers
int* arr[5];  // 5 pointers to int

// Dynamically allocated array of pointers
int** arr = malloc(5 * sizeof(int*));

// Array of pointers to structs
struct Token** tokens = malloc(count * sizeof(struct Token*));
```

### Memory Layout

When you have `token_t** tokens`:
```
tokens (token_t**)
    |
    v
+-------+-------+-------+
| ptr0  | ptr1  | ptr2  |  <- Array of pointers
+-------+-------+-------+
    |       |       |
    v       v       v
+-----+ +-----+ +-----+
|tok0 | |tok1 | |tok2 |    <- Individual token structs
+-----+ +-----+ +-----+
```

### Two-Level Allocation

Creating an array of pointers to structs requires two levels of allocation:

```c
// Level 1: Allocate the array of pointers
token_t** tokens = malloc(count * sizeof(token_t*));

// Level 2: Allocate each individual struct
for (size_t i = 0; i < count; i++) {
    tokens[i] = malloc(sizeof(token_t));
    // Initialize the struct...
}
```

### Two-Level Deallocation

You must free in reverse order:

```c
// First: Free each individual struct
for (size_t i = 0; i < count; i++) {
    free(tokens[i]);
}
// Then: Free the array of pointers
free(tokens);
```

## Your Task

1. Open `exercise.h` and examine the `token_t` struct
2. Open `exercise.c` and implement `create_token_pointer_array()`
   - Allocate an array of `token_t*` pointers
   - For each token in the input array, allocate a new `token_t` and copy the data
   - Return the array of pointers

## Files to Modify

- `exercise.c` - Implement the function (stub provided)

## Expected Behavior

```c
token_t tokens[2] = {
    {"hello", 1, 1},
    {"world", 2, 5}
};
token_t** result = create_token_pointer_array(tokens, 2);

// result[0] points to a NEW token_t with copied data
// result[1] points to a NEW token_t with copied data
// Neither points to the original tokens array
```

## Hints

- Use `malloc(count * sizeof(token_t*))` for the array
- Use `malloc(sizeof(token_t))` for each individual token
- Copy each field from the source token to the new token
- The `literal` field is a `char*` - you can copy the pointer (shallow copy)
