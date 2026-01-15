# Lesson 07-01: Pointer to Pointers

## Learning Objective

Understand double pointers (pointer to pointer) and when to use them.

## Concept Explanation

A **pointer to pointer** (double pointer) stores the address of another pointer:

```c
int value = 42;
int* ptr = &value;      // ptr points to value
int** ptr_ptr = &ptr;   // ptr_ptr points to ptr

// Dereferencing:
*ptr_ptr   // gives ptr (the address of value)
**ptr_ptr  // gives 42 (the value itself)
```

### Why Use Double Pointers?

1. **Modify a pointer in a function**:
```c
void allocate(int** pp) {
    *pp = malloc(sizeof(int));  // Changes the original pointer
}

int* ptr = NULL;
allocate(&ptr);  // ptr is now allocated!
```

2. **Arrays of strings** (array of char pointers):
```c
char** argv;  // Array of string pointers
```

3. **2D dynamic arrays**:
```c
int** matrix = malloc(rows * sizeof(int*));
for (int i = 0; i < rows; i++) {
    matrix[i] = malloc(cols * sizeof(int));
}
```

## Your Task

1. Open `exercise.c`
2. Implement `allocate_int()` that:
   - Takes a pointer to pointer and a value
   - Allocates memory for an int
   - Sets the pointer to point to the new memory
   - Stores the value in the allocated memory

## Files to Modify

- `exercise.c` - Implement the allocate_int function

## Expected Behavior

```c
int* ptr = NULL;
allocate_int(&ptr, 10);
// ptr now points to allocated memory containing 10
```

## Hints

- `*pointer_pointer = malloc(...)` sets where the original pointer points
- `**pointer_pointer = value` sets the value at that location
