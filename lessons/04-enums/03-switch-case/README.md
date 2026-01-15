# Lesson 04-03: Switch-Case with Enums

## Learning Objective

Learn how to use switch statements with enums to handle different cases cleanly.

## Concept Explanation

Switch statements work perfectly with enums because each enum value is a distinct integer constant:

```c
enum Direction { NORTH, SOUTH, EAST, WEST };

const char* direction_name(enum Direction dir) {
    switch (dir) {
        case NORTH:
            return "North";
        case SOUTH:
            return "South";
        case EAST:
            return "East";
        case WEST:
            return "West";
        default:
            return "Unknown";
    }
}
```

### Key Points

1. **Each case matches an enum value** - Use the enum constant name, not the number
2. **Use `break` or `return`** - Prevents fall-through to the next case
3. **Include `default`** - Handles unexpected values gracefully

### Why Switch + Enum?

- Compiler can warn if you miss a case
- More readable than if-else chains
- Efficient jump table optimization

## Your Task

1. Open `http.h` - The enum is already defined for you
2. Open `http.c` - Implement the `http_to_str` function
3. Use a switch statement to return the appropriate string for each HTTP code

## Files to Modify

- `http.c` - Implement the `http_to_str` function

## Expected Behavior

| Input | Output |
|-------|--------|
| `HTTP_BAD_REQUEST` | `"400 Bad Request"` |
| `HTTP_UNAUTHORIZED` | `"401 Unauthorized"` |
| `HTTP_NOT_FOUND` | `"404 Not Found"` |
| `HTTP_TEAPOT` | `"418 I AM A TEAPOT!"` |
| `HTTP_INTERNAL_SERVER_ERROR` | `"500 Internal Server Error"` |
| Unknown value | `"Unknown HTTP status code"` |

## Hints

- Return a string literal directly from each case
- Don't forget the `default` case for unknown codes
- You can use `break` after return, but it's not required
