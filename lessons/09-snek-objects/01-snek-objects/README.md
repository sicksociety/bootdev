# Lesson 09-01: Snek Objects

## Learning Objective

Understand the foundation of a dynamic type system by implementing a tagged union structure that can represent multiple types.

## Concept Explanation

In languages like Python, variables can hold any type of value. Under the hood, this is implemented using a **tagged union** - a struct that combines:

1. A **tag** (enum) indicating what type the value is
2. A **union** containing the actual data

### The Snek Object System

We'll build a simple object system called "Snek" (a playful reference to Python):

```c
// The tag tells us what type of data we're storing
typedef enum SnekObjectKind {
    INTEGER,
} snek_object_kind_t;

// The union holds the actual data
typedef union SnekObjectData {
    int v_int;
} snek_object_data_t;

// The complete object combines both
typedef struct SnekObject {
    snek_object_kind_t kind;   // What type is this?
    snek_object_data_t data;   // The actual value
} snek_object_t;
```

### Why Tagged Unions?

- **Type flexibility**: One pointer type can reference any kind of value
- **Runtime type checking**: We can check `kind` before accessing `data`
- **Memory efficiency**: Union only uses space for the largest member

## Your Task

Complete the `snekobject.h` header file with:

1. An enum `SnekObjectKind` with `INTEGER` as the first value
2. A union `SnekObjectData` with an `int v_int` field
3. A struct `SnekObject` combining the kind and data

## Files to Modify

- `snekobject.h` - Define the snek object types

## Hints

- The enum should use `typedef enum SnekObjectKind { ... } snek_object_kind_t;`
- The union should use `typedef union SnekObjectData { ... } snek_object_data_t;`
- The struct should use `typedef struct SnekObject { ... } snek_object_t;`
- INTEGER should be the first enum value (defaults to 0)
