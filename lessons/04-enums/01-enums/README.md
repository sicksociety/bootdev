# Lesson 04-01: Introduction to Enums

## Learning Objective

Understand how to define and use enumerations (enums) in C to create named integer constants.

## Concept Explanation

An **enum** (enumeration) is a user-defined type that consists of named integer constants. Enums make your code more readable by giving meaningful names to values.

```c
// Basic enum definition
enum Color {
    RED,    // 0
    GREEN,  // 1
    BLUE    // 2
};
```

By default, enum values start at 0 and increment by 1 for each subsequent value.

### Using Enums

```c
enum Color my_color = RED;

if (my_color == RED) {
    printf("The color is red!\n");
}
```

### Why Use Enums?

1. **Readability**: `RED` is clearer than `0`
2. **Type Safety**: The compiler can catch some mistakes
3. **Maintainability**: Easy to add new values

## Your Task

1. Open `color.h`
2. Define an enum called `Color` with three values: `RED`, `GREEN`, `BLUE`
3. The values should be 0, 1, 2 respectively (default behavior)

## Files to Modify

- `color.h` - Define the Color enum

## Expected Behavior

- `RED` should equal `0`
- `GREEN` should equal `1`
- `BLUE` should equal `2`

## Hints

- Use the `enum` keyword followed by the enum name
- List the values inside curly braces `{}`
- Don't forget the semicolon after the closing brace
- You don't need to assign values explicitly for this exercise
