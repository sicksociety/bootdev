# Lesson 06-03: Stack Overflow

## Learning Objective

Understand stack size limits and what causes stack overflow errors.

## Concept Explanation

The stack has a **limited size** (typically 1-8 MB). Exceeding this limit causes a **stack overflow**.

### Common Causes of Stack Overflow

1. **Infinite recursion**:
```c
void infinite() {
    infinite();  // Each call adds a stack frame
}
```

2. **Large local arrays**:
```c
void too_big() {
    int huge[10000000];  // 40 MB on stack - CRASH!
}
```

3. **Deep recursion**:
```c
int factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);  // Deep recursion for large n
}
```

### Safe Stack Usage

```c
// SAFE: Reasonable stack allocation
void safe() {
    char buffer[1024];  // 1 KB is fine
    int numbers[100];   // 400 bytes is fine
}

// DANGEROUS: Too much stack
void dangerous() {
    char buffer[1024 * 1024 * 10];  // 10 MB - likely crash!
}
```

### Checking Stack Size

On Linux, you can check stack size with:
```bash
ulimit -s  # Shows stack size in KB (usually 8192 = 8 MB)
```

## Your Task

1. Open `exercise.c`
2. Implement `create_pool()` that allocates a char array on the stack
3. Initialize it with "snek" and return the size

## Files to Modify

- `exercise.c` - Implement the create_pool function

## Expected Behavior

- `create_pool()` creates a 10KB buffer on the stack
- Returns the pool size (10240)
- Initializes first 5 chars to "snek\0"

## Hints

- Use `1024 * 10` for 10 KB
- Stack arrays are declared as: `char array[size];`
- Be careful not to allocate too much!
