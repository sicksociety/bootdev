# Lesson 08-01: Low-Level Stack

## Learning Objective

Implement a stack data structure from scratch using dynamic memory allocation.

## Concept Explanation

A **stack** is a Last-In-First-Out (LIFO) data structure. Think of a stack of plates - you add to the top and remove from the top.

### Stack Structure

```c
typedef struct Stack {
    size_t count;     // Current number of elements
    size_t capacity;  // Maximum elements before resize
    void** data;      // Array of pointers to elements
} my_stack_t;
```

### Operations

- `push`: Add element to top
- `pop`: Remove and return top element
- `peek`: View top element without removing

## Your Task

Implement `stack_new()` that creates a new stack with given capacity.

## Files to Modify

- `snekstack.c` - Implement stack_new function
