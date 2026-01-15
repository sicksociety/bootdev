# Garbage Collection

## Learning Objective

Understand what garbage collection is and why it's needed in programming languages.

## Concept Explanation

In languages like C, you manually manage memory with `malloc()` and `free()`. This gives you control but also responsibility - forget to free memory and you have a leak, free it twice and you have undefined behavior.

Many modern languages use **garbage collection (GC)** to automatically manage memory:

- **Go** - Uses a concurrent, tri-color mark-and-sweep collector
- **Python** - Uses reference counting with cycle detection
- **Java** - Uses generational garbage collection
- **JavaScript** - Uses mark-and-sweep

### Why Garbage Collection?

```c
// Manual memory management is error-prone
char *get_greeting() {
    char *msg = malloc(20);
    strcpy(msg, "Hello!");
    return msg;  // Caller must remember to free!
}

// Easy to leak memory
void process() {
    char *greeting = get_greeting();
    // Oops, forgot to free(greeting)!
}
```

With GC, the runtime tracks which objects are still in use and automatically frees those that aren't.

### Trade-offs

| Manual Memory | Garbage Collection |
|---------------|-------------------|
| Full control | Less control |
| No GC pauses | Potential pauses |
| Must track ownership | Automatic cleanup |
| Risk of leaks/double-free | Safer by default |

## Your Task

This is a conceptual lesson. The test file contains a simple quiz question about which languages use garbage collection.

1. Open `main.c`
2. Read the question and verify the answer
3. Run the test to confirm your understanding

## Hints

- C and C++ do NOT have built-in garbage collection
- Rust uses ownership/borrowing instead of GC
- Most scripting languages (Python, Ruby, JavaScript) use GC
