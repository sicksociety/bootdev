# Lesson 04-02: Non-Default Enum Values

## Learning Objective

Learn how to assign custom integer values to enum constants instead of using the default 0, 1, 2 sequence.

## Concept Explanation

By default, enum values start at 0 and increment. But you can assign any integer value you want:

```c
enum HttpStatus {
    OK = 200,
    NOT_FOUND = 404,
    SERVER_ERROR = 500
};
```

### Mixed Assignment

You can mix default and custom values:

```c
enum Priority {
    LOW,           // 0 (default)
    MEDIUM = 50,   // 50 (explicit)
    HIGH,          // 51 (continues from previous)
    CRITICAL = 100 // 100 (explicit)
};
```

### Typedef with Enums

A common pattern is to use `typedef` to create a shorter type name:

```c
typedef enum Color {
    RED = 10,
    GREEN = 20,
    BLUE = 30
} color_t;

// Now you can use:
color_t my_color = RED;
// Instead of:
enum Color my_color = RED;
```

## Your Task

1. Open `color.h`
2. Define an enum `Color` with custom RGB values for Neovim's green theme:
   - `RED` = 55
   - `GREEN` = 176
   - `BLUE` = 38
3. Use `typedef` to create a `color_t` type alias

## Files to Modify

- `color.h` - Define the Color enum with custom values

## Expected Behavior

- `RED` should equal `55`
- `GREEN` should equal `176`
- `BLUE` should equal `38`

## Hints

- Use `= value` after each enum constant to set its value
- The typedef syntax wraps the enum definition
- Don't forget the semicolon after the typedef
