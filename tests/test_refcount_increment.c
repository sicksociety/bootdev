/**
 * Property tests for refcount increment operation
 * 
 * **Feature: bootdev-c-practice, Property: Incrementing refcount N times results in refcount = 1 + N**
 * **Validates: Requirements 3.1, 6.4**
 * 
 * For any snek object and any number N of increment operations,
 * the final refcount SHALL equal 1 + N (initial refcount of 1 plus N increments).
 */

#include <stdlib.h>
#include "../include/munit.h"
#include "../include/bootlib.h"

// Include the snekobject implementation with refcount_inc
#include "../lessons/10-refcounting/03-increment/snekobject.h"

#define NUM_ITERATIONS 100

// Property: Incrementing refcount N times results in refcount = 1 + N for integers
munit_case(RUN, test_increment_n_times_integer, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        // Generate random integer value
        int value = munit_rand_int_range(-10000, 10000);
        snek_object_t *obj = new_snek_integer(value);
        munit_assert_not_null(obj, "Object allocation should succeed");
        
        // Initial refcount should be 1
        munit_assert_size(obj->refcount, ==, 1, "Initial refcount should be 1");
        
        // Generate random number of increments (0-50)
        int n = munit_rand_int_range(0, 50);
        
        // Increment N times
        for (int i = 0; i < n; i++) {
            refcount_inc(obj);
        }
        
        // Final refcount should be 1 + N
        size_t expected = 1 + (size_t)n;
        munit_assert_size(obj->refcount, ==, expected, "Refcount should be 1 + N");
        
        // Cleanup
        boot_free(obj);
    }
    
    munit_assert_true(boot_all_freed());
});

// Property: Incrementing refcount N times results in refcount = 1 + N for floats
munit_case(RUN, test_increment_n_times_float, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        // Generate random float value
        float value = (float)munit_rand_int_range(-10000, 10000) / 100.0f;
        snek_object_t *obj = new_snek_float(value);
        munit_assert_not_null(obj, "Object allocation should succeed");
        
        // Initial refcount should be 1
        munit_assert_size(obj->refcount, ==, 1, "Initial refcount should be 1");
        
        // Generate random number of increments (0-50)
        int n = munit_rand_int_range(0, 50);
        
        // Increment N times
        for (int i = 0; i < n; i++) {
            refcount_inc(obj);
        }
        
        // Final refcount should be 1 + N
        size_t expected = 1 + (size_t)n;
        munit_assert_size(obj->refcount, ==, expected, "Refcount should be 1 + N");
        
        // Cleanup
        boot_free(obj);
    }
    
    munit_assert_true(boot_all_freed());
});

// Property: Incrementing refcount N times results in refcount = 1 + N for strings
munit_case(RUN, test_increment_n_times_string, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        snek_object_t *obj = new_snek_string("test_string");
        munit_assert_not_null(obj, "Object allocation should succeed");
        
        // Initial refcount should be 1
        munit_assert_size(obj->refcount, ==, 1, "Initial refcount should be 1");
        
        // Generate random number of increments (0-50)
        int n = munit_rand_int_range(0, 50);
        
        // Increment N times
        for (int i = 0; i < n; i++) {
            refcount_inc(obj);
        }
        
        // Final refcount should be 1 + N
        size_t expected = 1 + (size_t)n;
        munit_assert_size(obj->refcount, ==, expected, "Refcount should be 1 + N");
        
        // Cleanup
        boot_free(obj->data.v_string);
        boot_free(obj);
    }
    
    munit_assert_true(boot_all_freed());
});

// Property: NULL handling - increment on NULL should not crash
munit_case(RUN, test_increment_null_safe, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        // Generate random number of increments on NULL (0-50)
        int n = munit_rand_int_range(0, 50);
        
        // Increment NULL N times - should not crash
        for (int i = 0; i < n; i++) {
            refcount_inc(NULL);
        }
    }
    // If we reach here, NULL was handled safely
    munit_assert_true(1);
});

int main() {
    MunitTest tests[] = {
        munit_test("/increment_n_times_integer", test_increment_n_times_integer),
        munit_test("/increment_n_times_float", test_increment_n_times_float),
        munit_test("/increment_n_times_string", test_increment_n_times_string),
        munit_test("/increment_null_safe", test_increment_null_safe),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("refcount_increment", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
