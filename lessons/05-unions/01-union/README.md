# Lesson 05-01: Introduction to Unions

## Learning Objective

Understand what unions are and how they allow storing different types in the same memory location.

## Concept Explanation

A **union** is like a struct, but all members share the same memory location. Only one member can hold a value at a time:

```c
union Data {
    int i;
    float f;
    char str[20];
};
```

### Union vs Struct

```c
// Struct: each member has its own memory
struct Point {
    int x;  // 4 bytes at offset 0
    int y;  // 4 bytes at offset 4
};  // Total: 8 bytes

// Union: all members share memory
union Value {
    int i;      // 4 bytes at offset 0
    float f;    // 4 bytes at offset 0 (same location!)
};  // Total: 4 bytes (size of largest member)
```

### Tagged Unions

A common pattern combines an enum "tag" with a union to track which type is stored:

```c
typedef enum { INTEGER, STRING } ObjectKind;

typedef union {
    int v_int;
    char* v_string;
} ObjectData;

typedef struct {
    ObjectKind kind;   // Tag: tells us which union member is valid
    ObjectData data;   // Union: holds the actual value
} Object;
```

## Your Task

1. Open `exercise.h` - Review the struct/union definitions
2. Open `exercise.c` - Implement `format_object()`
3. Use a switch on `obj.kind` to format the object correctly

## Files to Modify

- `exercise.c` - Implement the `format_object` function

## Expected Behavior

| Object Type | Output Format |
|-------------|---------------|
| INTEGER with value 5 | `"int:5"` |
| STRING with value "Hello!" | `"string:Hello!"` |

## Hints

- Use `sprintf(buffer, "format", value)` to write to the buffer
- Check `obj.kind` to determine which union member to access
- For INTEGER: access `obj.data.v_int`
- For STRING: access `obj.data.v_string`
