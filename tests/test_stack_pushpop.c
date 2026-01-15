/**
 * Property tests for stack push/pop operations
 * 
 * **Feature: bootdev-c-practice, Property: Push then pop returns original element**
 * **Validates: Requirements 3.1, 6.3**
 * 
 * For any valid element pushed onto a stack, popping immediately after
 * SHALL return the same element that was pushed.
 */

#include <stdlib.h>
#include <assert.h>
#include "../include/munit.h"
#include "../include/bootlib.h"

// Include the stack implementation from lesson 03-stack-pop
// which has both push and pop implemented
#include "../lessons/08-data-structures/03-stack-pop/snekstack.h"

#define NUM_ITERATIONS 100

// Property: Push then pop returns the original element for any integer
munit_case(RUN, test_push_pop_returns_original_int, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        my_stack_t* stack = stack_new(4);
        munit_assert_not_null(stack, "Stack allocation should succeed");
        
        // Generate a random integer value
        int value = munit_rand_int_range(-10000, 10000);
        int original = value;
        
        // Push the address of the value
        stack_push(stack, &value);
        
        // Pop should return the same pointer
        int* popped = (int*)stack_pop(stack);
        
        munit_assert_not_null(popped, "Popped value should not be NULL");
        munit_assert_ptr_equal(popped, &value);
        munit_assert_int(*popped, ==, original, "Popped value should equal original");
        
        // Cleanup
        boot_free(stack->data);
        boot_free(stack);
    }
    
    munit_assert_true(boot_all_freed());
});

// Property: Push N elements then pop N returns them in reverse order (LIFO)
munit_case(RUN, test_push_pop_lifo_order, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        my_stack_t* stack = stack_new(4);
        munit_assert_not_null(stack, "Stack allocation should succeed");
        
        // Generate random number of elements (1-20)
        int n = munit_rand_int_range(1, 20);
        int* values = malloc(n * sizeof(int));
        
        // Generate random values and push them
        for (int i = 0; i < n; i++) {
            values[i] = munit_rand_int_range(-10000, 10000);
            stack_push(stack, &values[i]);
        }
        
        // Pop all elements - should come out in reverse order
        for (int i = n - 1; i >= 0; i--) {
            int* popped = (int*)stack_pop(stack);
            munit_assert_not_null(popped, "Popped value should not be NULL");
            munit_assert_ptr_equal(popped, &values[i]);
            munit_assert_int(*popped, ==, values[i], "Popped value should match pushed value");
        }
        
        // Stack should be empty now
        void* empty_pop = stack_pop(stack);
        munit_assert_null(empty_pop, "Empty stack should return NULL");
        
        // Cleanup
        free(values);
        boot_free(stack->data);
        boot_free(stack);
    }
    
    munit_assert_true(boot_all_freed());
});

// Property: Push then pop preserves pointer identity for any pointer
munit_case(RUN, test_push_pop_preserves_pointer, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        my_stack_t* stack = stack_new(4);
        munit_assert_not_null(stack, "Stack allocation should succeed");
        
        // Allocate a random-sized block
        size_t size = munit_rand_int_range(1, 1024);
        void* ptr = boot_malloc(size);
        munit_assert_not_null(ptr, "Allocation should succeed");
        
        // Push the pointer
        stack_push(stack, ptr);
        
        // Pop should return the exact same pointer
        void* popped = stack_pop(stack);
        munit_assert_ptr_equal(popped, ptr);
        
        // Cleanup
        boot_free(ptr);
        boot_free(stack->data);
        boot_free(stack);
    }
    
    munit_assert_true(boot_all_freed());
});

int main() {
    MunitTest tests[] = {
        munit_test("/push_pop_returns_original", test_push_pop_returns_original_int),
        munit_test("/push_pop_lifo_order", test_push_pop_lifo_order),
        munit_test("/push_pop_preserves_pointer", test_push_pop_preserves_pointer),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("stack_pushpop", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
