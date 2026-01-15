# Boot.dev C Memory Management Practice Environment

A structured local practice environment for the Boot.dev "Learn Memory Management in C" course. Practice C programming with unit tests for each lesson without needing a paid subscription.

## Prerequisites

- Linux or WSL (Windows Subsystem for Linux)
- GCC compiler
- CMake (version 3.10+)
- Make

### Installing on Ubuntu/Debian (or WSL)

```bash
sudo apt update
sudo apt install build-essential cmake
```

## Quick Start

1. **Build the project:**
   ```bash
   mkdir build && cd build
   cmake ..
   make
   ```

2. **Run all tests:**
   ```bash
   make run
   ```

3. **Run a specific lesson:**
   ```bash
   ./lesson_04_01  # Run Chapter 4, Lesson 1
   ```

## Project Structure

```
bootdev-c-practice/
├── lessons/           # All lesson exercises organized by chapter
│   ├── 04-enums/      # Chapter 4: Enums
│   ├── 05-unions/     # Chapter 5: Unions
│   ├── 06-stack-heap/ # Chapter 6: Stack and Heap
│   ├── 07-pointers/   # Chapter 7: Advanced Pointers
│   ├── 08-data-structures/ # Chapter 8: Data Structures
│   ├── 09-snek-objects/    # Chapter 9: Snek Objects
│   ├── 10-refcounting/     # Chapter 10: Reference Counting
│   └── 11-mark-sweep/      # Chapter 11: Mark and Sweep
├── vendor/munit/      # µnit testing framework
├── include/           # Shared headers (bootlib.h)
└── src/               # Shared source (bootlib.c)
```

## How to Practice

1. Navigate to a lesson directory (e.g., `lessons/04-enums/01-enums/`)
2. Read the `README.md` to understand the concept
3. Open the stub file(s) and look for `// TODO:` comments
4. Implement the required code
5. Build and run the tests to verify your solution

## Course Chapters

| Chapter | Topic | Lessons |
|---------|-------|---------|
| 4 | Enums | Basic enums, custom values, switch-case, sizeof |
| 5 | Unions | Union basics, memory layout, sizing, tagged unions |
| 6 | Stack & Heap | Stack memory, heap, malloc, free, endianness |
| 7 | Pointers | Double pointers, arrays, void pointers, swapping |
| 8 | Data Structures | Stack implementation with push, pop, free |
| 9 | Snek Objects | Object system with integers, floats, strings, arrays |
| 10 | Reference Counting | Garbage collection with refcount increment/decrement |
| 11 | Mark & Sweep | Cycle handling, VM frames, mark and sweep GC |

## Progress Tracking

Run the progress script to see your completion status:

```bash
./run_all.sh
```

This shows passed/failed tests for each lesson and overall chapter progress.

## Tips for Beginners

- Start with Chapter 4 (Enums) - it's the easiest
- Read each lesson's README carefully before coding
- Don't look at solutions until you've tried yourself
- Use `printf` for debugging if tests fail
- Memory errors? Check your `malloc`/`free` pairs

## Credits

Based on the Boot.dev "Learn Memory Management in C" course.
Reference implementation: https://git.riyyi.com/riyyi/bootdev-c.git
