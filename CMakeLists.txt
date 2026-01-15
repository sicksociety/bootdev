cmake_minimum_required(VERSION 3.10)
project(bootdev_c_practice C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/vendor/munit)

# Build munit as a library
add_library(munit STATIC vendor/munit/munit.c)

# Build bootlib as a library
add_library(bootlib STATIC src/bootlib.c)
target_include_directories(bootlib PUBLIC ${CMAKE_SOURCE_DIR}/include)

# Bootlib test
add_executable(test_bootlib tests/test_bootlib.c)
target_link_libraries(test_bootlib munit bootlib)

# Stack push/pop property test
add_executable(test_stack_pushpop 
    tests/test_stack_pushpop.c
    lessons/08-data-structures/03-stack-pop/snekstack.c)
target_link_libraries(test_stack_pushpop munit bootlib)

# Chapter 4: Enums
add_executable(lesson_04_01 lessons/04-enums/01-enums/main.c)
target_link_libraries(lesson_04_01 munit)

add_executable(lesson_04_02 lessons/04-enums/02-non-default-values/main.c)
target_link_libraries(lesson_04_02 munit)

add_executable(lesson_04_03 
    lessons/04-enums/03-switch-case/main.c
    lessons/04-enums/03-switch-case/http.c)
target_link_libraries(lesson_04_03 munit)

add_executable(lesson_04_04
    lessons/04-enums/04-sizeof-enum/main.c
    lessons/04-enums/04-sizeof-enum/sizes.c)
target_link_libraries(lesson_04_04 munit)

# Chapter 5: Unions
add_executable(lesson_05_01
    lessons/05-unions/01-union/main.c
    lessons/05-unions/01-union/exercise.c)
target_link_libraries(lesson_05_01 munit)

add_executable(lesson_05_02
    lessons/05-unions/02-memory-layout/main.c
    lessons/05-unions/02-memory-layout/layout.c)
target_link_libraries(lesson_05_02 munit)

add_executable(lesson_05_03
    lessons/05-unions/03-union-size/main.c
    lessons/05-unions/03-union-size/sizes.c)
target_link_libraries(lesson_05_03 munit)

add_executable(lesson_05_04 lessons/05-unions/04-helper-fields/main.c)
target_link_libraries(lesson_05_04 munit)

# Chapter 6: Stack and Heap
add_executable(lesson_06_01
    lessons/06-stack-heap/01-the-stack/main.c
    lessons/06-stack-heap/01-the-stack/exercise.c)
target_link_libraries(lesson_06_01 munit)

add_executable(lesson_06_02
    lessons/06-stack-heap/02-why-a-stack/main.c
    lessons/06-stack-heap/02-why-a-stack/exercise.c)
target_link_libraries(lesson_06_02 munit)

add_executable(lesson_06_03
    lessons/06-stack-heap/03-stack-overflow/main.c
    lessons/06-stack-heap/03-stack-overflow/exercise.c)
target_link_libraries(lesson_06_03 munit)

add_executable(lesson_06_04
    lessons/06-stack-heap/04-pointers-to-stack/main.c
    lessons/06-stack-heap/04-pointers-to-stack/exercise.c)
target_link_libraries(lesson_06_04 munit)

add_executable(lesson_06_05
    lessons/06-stack-heap/05-the-heap/main.c
    lessons/06-stack-heap/05-the-heap/exercise.c)
target_link_libraries(lesson_06_05 munit)

add_executable(lesson_06_06
    lessons/06-stack-heap/06-malloc/main.c
    lessons/06-stack-heap/06-malloc/exercise.c)
target_link_libraries(lesson_06_06 munit)

add_executable(lesson_06_07
    lessons/06-stack-heap/07-free/main.c
    lessons/06-stack-heap/07-free/exercise.c)
target_link_libraries(lesson_06_07 munit)

add_executable(lesson_06_08
    lessons/06-stack-heap/08-endianness/main.c
    lessons/06-stack-heap/08-endianness/exercise.c)
target_link_libraries(lesson_06_08 munit)

# Chapter 7: Advanced Pointers
add_executable(lesson_07_01
    lessons/07-pointers/01-pointer-pointers/main.c
    lessons/07-pointers/01-pointer-pointers/exercise.c)
target_link_libraries(lesson_07_01 munit)

add_executable(lesson_07_02
    lessons/07-pointers/02-array-of-pointers/main.c
    lessons/07-pointers/02-array-of-pointers/exercise.c)
target_link_libraries(lesson_07_02 munit)

add_executable(lesson_07_03
    lessons/07-pointers/03-void-pointers/main.c
    lessons/07-pointers/03-void-pointers/exercise.c)
target_link_libraries(lesson_07_03 munit)

add_executable(lesson_07_04
    lessons/07-pointers/04-swapping-integers/main.c
    lessons/07-pointers/04-swapping-integers/exercise.c)
target_link_libraries(lesson_07_04 munit)

add_executable(lesson_07_05
    lessons/07-pointers/05-swapping-strings/main.c
    lessons/07-pointers/05-swapping-strings/exercise.c)
target_link_libraries(lesson_07_05 munit)

add_executable(lesson_07_06
    lessons/07-pointers/06-generic-swap/main.c
    lessons/07-pointers/06-generic-swap/exercise.c)
target_link_libraries(lesson_07_06 munit bootlib)

# Chapter 8: Data Structures
add_executable(lesson_08_01
    lessons/08-data-structures/01-low-level-stack/main.c
    lessons/08-data-structures/01-low-level-stack/snekstack.c)
target_link_libraries(lesson_08_01 munit bootlib)

add_executable(lesson_08_02
    lessons/08-data-structures/02-stack-push/main.c
    lessons/08-data-structures/02-stack-push/snekstack.c)
target_link_libraries(lesson_08_02 munit bootlib)

add_executable(lesson_08_03
    lessons/08-data-structures/03-stack-pop/main.c
    lessons/08-data-structures/03-stack-pop/snekstack.c)
target_link_libraries(lesson_08_03 munit bootlib)

add_executable(lesson_08_04
    lessons/08-data-structures/04-stack-free/main.c
    lessons/08-data-structures/04-stack-free/snekstack.c)
target_link_libraries(lesson_08_04 munit bootlib)

add_executable(lesson_08_05
    lessons/08-data-structures/05-dangerous-push/main.c
    lessons/08-data-structures/05-dangerous-push/snekstack.c
    lessons/08-data-structures/05-dangerous-push/exercise.c)
target_link_libraries(lesson_08_05 munit)

add_executable(lesson_08_06
    lessons/08-data-structures/06-multiple-types/main.c
    lessons/08-data-structures/06-multiple-types/snekstack.c
    lessons/08-data-structures/06-multiple-types/exercise.c)
target_link_libraries(lesson_08_06 munit)

# Chapter 9: Snek Objects
add_executable(lesson_09_01 lessons/09-snek-objects/01-snek-objects/main.c)
target_link_libraries(lesson_09_01 munit)

add_executable(lesson_09_02
    lessons/09-snek-objects/02-integer/main.c
    lessons/09-snek-objects/02-integer/snekobject.c)
target_link_libraries(lesson_09_02 munit)

add_executable(lesson_09_03
    lessons/09-snek-objects/03-float/main.c
    lessons/09-snek-objects/03-float/snekobject.c)
target_link_libraries(lesson_09_03 munit bootlib)

add_executable(lesson_09_04
    lessons/09-snek-objects/04-string/main.c
    lessons/09-snek-objects/04-string/snekobject.c)
target_link_libraries(lesson_09_04 munit bootlib)

add_executable(lesson_09_05
    lessons/09-snek-objects/05-vector3/main.c
    lessons/09-snek-objects/05-vector3/snekobject.c)
target_link_libraries(lesson_09_05 munit bootlib)

add_executable(lesson_09_06
    lessons/09-snek-objects/06-arrays/main.c
    lessons/09-snek-objects/06-arrays/snekobject.c)
target_link_libraries(lesson_09_06 munit bootlib)

add_executable(lesson_09_07
    lessons/09-snek-objects/07-get-and-set/main.c
    lessons/09-snek-objects/07-get-and-set/snekobject.c)
target_link_libraries(lesson_09_07 munit bootlib)

add_executable(lesson_09_08
    lessons/09-snek-objects/08-length/main.c
    lessons/09-snek-objects/08-length/snekobject.c)
target_link_libraries(lesson_09_08 munit bootlib)

# Chapter 10: Reference Counting
add_executable(lesson_10_01 lessons/10-refcounting/01-garbage-collector/main.c)
target_link_libraries(lesson_10_01 munit)

add_executable(lesson_10_02
    lessons/10-refcounting/02-refcounting/main.c
    lessons/10-refcounting/02-refcounting/snekobject.c)
target_link_libraries(lesson_10_02 munit bootlib)

add_executable(lesson_10_03
    lessons/10-refcounting/03-increment/main.c
    lessons/10-refcounting/03-increment/snekobject.c)
target_link_libraries(lesson_10_03 munit bootlib)

# Refcount increment property test
add_executable(test_refcount_increment
    tests/test_refcount_increment.c
    lessons/10-refcounting/03-increment/snekobject.c)
target_link_libraries(test_refcount_increment munit bootlib)

add_executable(lesson_10_04
    lessons/10-refcounting/04-decrement-and-free/main.c
    lessons/10-refcounting/04-decrement-and-free/snekobject.c)
target_link_libraries(lesson_10_04 munit bootlib)

# Refcount decrement property test
add_executable(test_refcount_decrement
    tests/test_refcount_decrement.c
    lessons/10-refcounting/04-decrement-and-free/snekobject.c)
target_link_libraries(test_refcount_decrement munit bootlib)

add_executable(lesson_10_05
    lessons/10-refcounting/05-vectors/main.c
    lessons/10-refcounting/05-vectors/snekobject.c)
target_link_libraries(lesson_10_05 munit bootlib)

add_executable(lesson_10_06
    lessons/10-refcounting/06-arrays/main.c
    lessons/10-refcounting/06-arrays/snekobject.c)
target_link_libraries(lesson_10_06 munit bootlib)

add_executable(lesson_10_07 lessons/10-refcounting/07-refcounting-review/main.c)
target_link_libraries(lesson_10_07 munit)

# Chapter 11: Mark and Sweep
add_executable(lesson_11_01
    lessons/11-mark-sweep/01-handling-cycles/main.c
    lessons/11-mark-sweep/01-handling-cycles/snekobject.c)
target_link_libraries(lesson_11_01 munit bootlib)

add_executable(lesson_11_02
    lessons/11-mark-sweep/02-pros-and-cons/main.c
    lessons/11-mark-sweep/02-pros-and-cons/vm.c
    lessons/11-mark-sweep/02-pros-and-cons/stack.c)
target_link_libraries(lesson_11_02 munit bootlib)

add_executable(lesson_11_03
    lessons/11-mark-sweep/03-stack-frames/main.c
    lessons/11-mark-sweep/03-stack-frames/vm.c
    lessons/11-mark-sweep/03-stack-frames/stack.c)
target_link_libraries(lesson_11_03 munit bootlib)

add_executable(lesson_11_04
    lessons/11-mark-sweep/04-tracking-objects/main.c
    lessons/11-mark-sweep/04-tracking-objects/vm.c
    lessons/11-mark-sweep/04-tracking-objects/stack.c
    lessons/11-mark-sweep/04-tracking-objects/sneknew.c)
target_link_libraries(lesson_11_04 munit bootlib)

add_executable(lesson_11_05
    lessons/11-mark-sweep/05-free/main.c
    lessons/11-mark-sweep/05-free/vm.c
    lessons/11-mark-sweep/05-free/stack.c
    lessons/11-mark-sweep/05-free/sneknew.c
    lessons/11-mark-sweep/05-free/snekobject.c)
target_link_libraries(lesson_11_05 munit bootlib)

add_executable(lesson_11_06
    lessons/11-mark-sweep/06-frame-references/main.c
    lessons/11-mark-sweep/06-frame-references/vm.c
    lessons/11-mark-sweep/06-frame-references/stack.c
    lessons/11-mark-sweep/06-frame-references/sneknew.c
    lessons/11-mark-sweep/06-frame-references/snekobject.c)
target_link_libraries(lesson_11_06 munit bootlib)

add_executable(lesson_11_07
    lessons/11-mark-sweep/07-mark-and-sweep/main.c
    lessons/11-mark-sweep/07-mark-and-sweep/vm.c
    lessons/11-mark-sweep/07-mark-and-sweep/stack.c
    lessons/11-mark-sweep/07-mark-and-sweep/sneknew.c
    lessons/11-mark-sweep/07-mark-and-sweep/snekobject.c)
target_link_libraries(lesson_11_07 munit bootlib)

add_executable(lesson_11_08
    lessons/11-mark-sweep/08-mark/main.c
    lessons/11-mark-sweep/08-mark/vm.c
    lessons/11-mark-sweep/08-mark/stack.c
    lessons/11-mark-sweep/08-mark/sneknew.c
    lessons/11-mark-sweep/08-mark/snekobject.c)
target_link_libraries(lesson_11_08 munit bootlib)

# Mark phase property test
add_executable(test_mark_phase
    tests/test_mark_phase.c
    lessons/11-mark-sweep/08-mark/vm.c
    lessons/11-mark-sweep/08-mark/stack.c
    lessons/11-mark-sweep/08-mark/sneknew.c
    lessons/11-mark-sweep/08-mark/snekobject.c)
target_link_libraries(test_mark_phase munit bootlib)

add_executable(lesson_11_09
    lessons/11-mark-sweep/09-trace/main.c
    lessons/11-mark-sweep/09-trace/vm.c
    lessons/11-mark-sweep/09-trace/stack.c
    lessons/11-mark-sweep/09-trace/sneknew.c
    lessons/11-mark-sweep/09-trace/snekobject.c)
target_link_libraries(lesson_11_09 munit bootlib)

add_executable(lesson_11_10
    lessons/11-mark-sweep/10-sweep/main.c
    lessons/11-mark-sweep/10-sweep/vm.c
    lessons/11-mark-sweep/10-sweep/stack.c
    lessons/11-mark-sweep/10-sweep/sneknew.c
    lessons/11-mark-sweep/10-sweep/snekobject.c)
target_link_libraries(lesson_11_10 munit bootlib)

# Sweep phase property test
add_executable(test_sweep_phase
    tests/test_sweep_phase.c
    lessons/11-mark-sweep/10-sweep/vm.c
    lessons/11-mark-sweep/10-sweep/stack.c
    lessons/11-mark-sweep/10-sweep/sneknew.c
    lessons/11-mark-sweep/10-sweep/snekobject.c)
target_link_libraries(test_sweep_phase munit bootlib)

# Build system property test
add_executable(test_build_system tests/test_build_system.c)
target_link_libraries(test_build_system munit bootlib)

# Custom target to run all tests
add_custom_target(run
    COMMAND echo "Running all lesson tests..."
    DEPENDS test_bootlib
            lesson_04_01 lesson_04_02 lesson_04_03 lesson_04_04
            lesson_05_01 lesson_05_02 lesson_05_03 lesson_05_04
            lesson_06_01 lesson_06_02 lesson_06_03 lesson_06_04
            lesson_06_05 lesson_06_06 lesson_06_07 lesson_06_08
            lesson_07_01 lesson_07_02 lesson_07_03 lesson_07_04
            lesson_07_05 lesson_07_06
            lesson_08_01 lesson_08_02 lesson_08_03 lesson_08_04
            lesson_08_05 lesson_08_06
            lesson_09_01 lesson_09_02 lesson_09_03 lesson_09_04
            lesson_09_05 lesson_09_06 lesson_09_07 lesson_09_08
            lesson_10_01 lesson_10_02 lesson_10_03 lesson_10_04
            lesson_10_05 lesson_10_06 lesson_10_07
)
