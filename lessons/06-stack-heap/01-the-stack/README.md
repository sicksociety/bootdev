# Lesson 06-01: The Stack

## Learning Objective

Understand what the stack is and how function calls use stack memory.

## Concept Explanation

The **stack** is a region of memory used for:
- Local variables
- Function parameters
- Return addresses

### How the Stack Works

When you call a function:
1. A new **stack frame** is created
2. Local variables are allocated in this frame
3. When the function returns, the frame is destroyed

```c
void foo() {
    int x = 10;  // x lives on the stack
    int y = 20;  // y lives on the stack
}  // x and y are automatically destroyed here
```

### Stack Grows Downward

On most systems, the stack grows from high memory addresses to low:

```
High Address
┌─────────────────┐
│  main() frame   │
├─────────────────┤
│  foo() frame    │  ← Stack grows down
├─────────────────┤
│  bar() frame    │
└─────────────────┘
Low Address
```

### Automatic Memory Management

Stack memory is automatically managed:
- Allocated when function is called
- Freed when function returns
- No need to manually free!

## Your Task

1. Open `exercise.c`
2. Implement three functions that print messages
3. Each function should call `printStackPointerDiff()` to show stack usage

## Files to Modify

- `exercise.c` - Implement the print functions

## Expected Behavior

Each function prints a message and shows the stack pointer offset from the previous call.

## Hints

- Use `printf()` to print messages
- Call `printStackPointerDiff()` at the start of each function
- The stack pointer offset shows how much stack space each call uses
