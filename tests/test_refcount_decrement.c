/**
 * Property tests for refcount decrement operation
 * 
 * **Feature: bootdev-c-practice, Property: Decrementing to zero frees memory exactly once**
 * **Validates: Requirements 3.4, 6.4**
 * 
 * For any snek object with refcount N, decrementing N times SHALL free the memory
 * exactly once (when refcount reaches 0).
 */

#include <stdlib.h>
#include "../include/munit.h"
#include "../include/bootlib.h"

// Include the snekobject implementation with refcount_dec
#include "../lessons/10-refcounting/04-decrement-and-free/snekobject.h"

#define NUM_ITERATIONS 100

// Property: Decrementing to zero frees memory exactly once for integers
munit_case(RUN, test_decrement_to_zero_frees_integer, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        // Generate random integer value
        int value = munit_rand_int_range(-10000, 10000);
        snek_object_t *obj = new_snek_integer(value);
        munit_assert_not_null(obj, "allocation");
        
        // Generate random number of additional references (0-20)
        int extra_refs = munit_rand_int_range(0, 20);
        
        // Increment to create extra references
        for (int i = 0; i < extra_refs; i++) {
            refcount_inc(obj);
        }
        
        // Total refcount should be 1 + extra_refs
        size_t expected_refcount = 1 + (size_t)extra_refs;
        munit_assert_size(obj->refcount, ==, expected_refcount, "refcount");
        
        // Object should not be freed yet
        assert_false(boot_is_freed(obj));
        
        // Decrement all but one reference
        for (int i = 0; i < extra_refs; i++) {
            refcount_dec(obj);
            assert_false(boot_is_freed(obj));
        }
        
        // Final decrement should free the object
        refcount_dec(obj);
        assert_true(boot_is_freed(obj));
        assert_true(boot_all_freed());
    }
});

// Property: Decrementing to zero frees memory exactly once for floats
munit_case(RUN, test_decrement_to_zero_frees_float, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        // Generate random float value
        float value = (float)munit_rand_int_range(-10000, 10000) / 100.0f;
        snek_object_t *obj = new_snek_float(value);
        munit_assert_not_null(obj, "allocation");
        
        // Generate random number of additional references (0-20)
        int extra_refs = munit_rand_int_range(0, 20);
        
        // Increment to create extra references
        for (int i = 0; i < extra_refs; i++) {
            refcount_inc(obj);
        }
        
        // Object should not be freed yet
        assert_false(boot_is_freed(obj));
        
        // Decrement all references
        for (int i = 0; i <= extra_refs; i++) {
            if (i < extra_refs) {
                refcount_dec(obj);
                assert_false(boot_is_freed(obj));
            } else {
                refcount_dec(obj);
                assert_true(boot_is_freed(obj));
            }
        }
        
        assert_true(boot_all_freed());
    }
});

// Property: Decrementing to zero frees string data and object
munit_case(RUN, test_decrement_to_zero_frees_string, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        snek_object_t *obj = new_snek_string("test_string_data");
        munit_assert_not_null(obj, "allocation");
        
        // Generate random number of additional references (0-20)
        int extra_refs = munit_rand_int_range(0, 20);
        
        // Increment to create extra references
        for (int i = 0; i < extra_refs; i++) {
            refcount_inc(obj);
        }
        
        // Object should not be freed yet
        assert_false(boot_is_freed(obj));
        
        // Decrement all but one reference
        for (int i = 0; i < extra_refs; i++) {
            refcount_dec(obj);
            assert_false(boot_is_freed(obj));
        }
        
        // Final decrement should free both string data and object
        refcount_dec(obj);
        assert_true(boot_is_freed(obj));
        assert_true(boot_all_freed());
    }
});

// Property: NULL handling - decrement on NULL should not crash
munit_case(RUN, test_decrement_null_safe, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        // Decrement NULL should not crash
        refcount_dec(NULL);
    }
    // If we reach here, NULL was handled safely
    assert_true(1);
});

int main() {
    MunitTest tests[] = {
        munit_test("/decrement_to_zero_frees_integer", test_decrement_to_zero_frees_integer),
        munit_test("/decrement_to_zero_frees_float", test_decrement_to_zero_frees_float),
        munit_test("/decrement_to_zero_frees_string", test_decrement_to_zero_frees_string),
        munit_test("/decrement_null_safe", test_decrement_null_safe),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("refcount_decrement", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
