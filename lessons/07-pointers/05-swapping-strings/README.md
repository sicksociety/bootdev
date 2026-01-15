# Lesson 07-05: Swapping Strings

## Learning Objective

Learn how to swap string pointers using double pointers.

## Concept Explanation

Swapping strings in C is different from swapping integers because strings are represented as `char*` pointers. To swap them, we need to swap the pointers themselves, not the characters.

### Why Double Pointers?

When you pass a pointer to a function, you're passing a copy of the address. To modify the original pointer, you need a pointer to the pointer:

```c
void swap_strings(char** a, char** b) {
    // *a and *b are the actual char* pointers
    // We can modify them to point to different strings
}
```

### Memory Visualization

Before swap:
```
a (char**) --> [ptr_a] --> "Hello"
b (char**) --> [ptr_b] --> "World"
```

After swap:
```
a (char**) --> [ptr_a] --> "World"  (ptr_a now points to "World")
b (char**) --> [ptr_b] --> "Hello"  (ptr_b now points to "Hello")
```

### The Swap Pattern

```c
void swap_strings(char** a, char** b) {
    char* temp = *a;  // Save what a points to
    *a = *b;          // a now points to what b pointed to
    *b = temp;        // b now points to what a originally pointed to
}
```

### Usage

```c
char* str1 = "Hello";
char* str2 = "Goodbye";

swap_strings(&str1, &str2);  // Pass addresses of the pointers

// Now str1 == "Goodbye" and str2 == "Hello"
```

## Your Task

1. Open `exercise.c`
2. Implement `swap_strings()` that swaps two string pointers
3. Use a temporary variable to hold one pointer during the swap

## Files to Modify

- `exercise.c` - Implement the function (stub provided)

## Expected Behavior

```c
char* a = "Hello";
char* b = "Goodbye";
swap_strings(&a, &b);
// a now points to "Goodbye"
// b now points to "Hello"
```

## Hints

- Dereference once (`*a`) to get the `char*` pointer
- Use a `char*` temporary variable
- The swap pattern is the same as swapping integers, just with pointers
