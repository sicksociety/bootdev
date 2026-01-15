/**
 * Property tests for sweep phase of garbage collection
 * 
 * **Feature: bootdev-c-practice, Property: Sweep frees exactly the unmarked objects**
 * **Validates: Requirements 3.4, 6.4**
 * 
 * For any set of objects where some are marked and some are not,
 * after calling sweep(), all unmarked objects SHALL be freed and
 * all marked objects SHALL survive with is_marked reset to false.
 */

#include <stdlib.h>
#include <assert.h>
#include "../include/munit.h"
#include "../include/bootlib.h"

// Include the sweep implementation from lesson 10-sweep
#include "../lessons/11-mark-sweep/10-sweep/stack.h"
#include "../lessons/11-mark-sweep/10-sweep/snekobject.h"
#include "../lessons/11-mark-sweep/10-sweep/vm.h"
#include "../lessons/11-mark-sweep/10-sweep/sneknew.h"

#define NUM_ITERATIONS 100

// Helper to create a random snek object
static snek_object_t* create_random_object(vm_t *vm) {
    int type = munit_rand_int_range(0, 2);
    switch (type) {
        case 0:
            return new_snek_integer(vm, munit_rand_int_range(-10000, 10000));
        case 1:
            return new_snek_float(vm, (float)munit_rand_int_range(-10000, 10000) / 100.0f);
        case 2:
        default:
            return new_snek_string(vm, "test");
    }
}

// Property: Unreferenced objects are freed after GC
munit_case(RUN, test_unreferenced_freed, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        vm_t *vm = vm_new();
        munit_assert_not_null(vm, "VM allocation should succeed");
        
        frame_t *frame = vm_new_frame(vm);
        munit_assert_not_null(frame, "Frame allocation should succeed");
        
        // Generate random number of referenced objects (1-10)
        int n_referenced = munit_rand_int_range(1, 10);
        // Generate random number of unreferenced objects (1-10)
        int n_unreferenced = munit_rand_int_range(1, 10);
        
        snek_object_t **referenced = malloc(n_referenced * sizeof(snek_object_t*));
        snek_object_t **unreferenced = malloc(n_unreferenced * sizeof(snek_object_t*));
        
        // Create referenced objects
        for (int i = 0; i < n_referenced; i++) {
            referenced[i] = create_random_object(vm);
            frame_reference_object(frame, referenced[i]);
        }
        
        // Create unreferenced objects
        for (int i = 0; i < n_unreferenced; i++) {
            unreferenced[i] = create_random_object(vm);
        }
        
        // Run garbage collection
        vm_collect_garbage(vm);
        
        // Verify referenced objects are NOT freed
        for (int i = 0; i < n_referenced; i++) {
            munit_assert_false(boot_is_freed(referenced[i]));
        }
        
        // Verify unreferenced objects ARE freed
        for (int i = 0; i < n_unreferenced; i++) {
            munit_assert_true(boot_is_freed(unreferenced[i]));
        }
        
        // Verify object count is correct
        munit_assert_int(vm->objects->count, ==, n_referenced, "Only referenced objects remain");
        
        // Cleanup
        free(referenced);
        free(unreferenced);
        vm_free(vm);
    }
    
    munit_assert_true(boot_all_freed());
});

// Property: Marks are reset after sweep
munit_case(RUN, test_marks_reset_after_sweep, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        vm_t *vm = vm_new();
        munit_assert_not_null(vm, "VM allocation should succeed");
        
        frame_t *frame = vm_new_frame(vm);
        munit_assert_not_null(frame, "Frame allocation should succeed");
        
        // Generate random number of objects (1-20)
        int n = munit_rand_int_range(1, 20);
        snek_object_t **objects = malloc(n * sizeof(snek_object_t*));
        
        // Create and reference all objects
        for (int i = 0; i < n; i++) {
            objects[i] = create_random_object(vm);
            frame_reference_object(frame, objects[i]);
        }
        
        // Run garbage collection
        vm_collect_garbage(vm);
        
        // Verify all marks are reset to false
        for (int i = 0; i < n; i++) {
            munit_assert_false(objects[i]->is_marked);
        }
        
        // Cleanup
        free(objects);
        vm_free(vm);
    }
    
    munit_assert_true(boot_all_freed());
});

// Property: Multiple GC cycles work correctly
munit_case(RUN, test_multiple_gc_cycles, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        vm_t *vm = vm_new();
        munit_assert_not_null(vm, "VM allocation should succeed");
        
        frame_t *frame = vm_new_frame(vm);
        munit_assert_not_null(frame, "Frame allocation should succeed");
        
        // Create some referenced objects
        int n_keep = munit_rand_int_range(1, 5);
        snek_object_t **keep = malloc(n_keep * sizeof(snek_object_t*));
        for (int i = 0; i < n_keep; i++) {
            keep[i] = create_random_object(vm);
            frame_reference_object(frame, keep[i]);
        }
        
        // Run multiple GC cycles
        int cycles = munit_rand_int_range(2, 5);
        for (int c = 0; c < cycles; c++) {
            // Create some garbage each cycle
            int n_garbage = munit_rand_int_range(1, 5);
            for (int i = 0; i < n_garbage; i++) {
                create_random_object(vm);  // Not referenced
            }
            
            vm_collect_garbage(vm);
            
            // Verify kept objects survive
            for (int i = 0; i < n_keep; i++) {
                munit_assert_false(boot_is_freed(keep[i]));
            }
            
            // Verify object count
            munit_assert_int(vm->objects->count, ==, n_keep, "Only kept objects remain");
        }
        
        // Cleanup
        free(keep);
        vm_free(vm);
    }
    
    munit_assert_true(boot_all_freed());
});

// Property: Frame pop causes objects to be collected
munit_case(RUN, test_frame_pop_enables_collection, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        vm_t *vm = vm_new();
        munit_assert_not_null(vm, "VM allocation should succeed");
        
        frame_t *frame1 = vm_new_frame(vm);
        frame_t *frame2 = vm_new_frame(vm);
        
        // Create objects in frame1
        int n1 = munit_rand_int_range(1, 5);
        snek_object_t **objs1 = malloc(n1 * sizeof(snek_object_t*));
        for (int i = 0; i < n1; i++) {
            objs1[i] = create_random_object(vm);
            frame_reference_object(frame1, objs1[i]);
        }
        
        // Create objects in frame2
        int n2 = munit_rand_int_range(1, 5);
        snek_object_t **objs2 = malloc(n2 * sizeof(snek_object_t*));
        for (int i = 0; i < n2; i++) {
            objs2[i] = create_random_object(vm);
            frame_reference_object(frame2, objs2[i]);
        }
        
        // Pop frame2 and collect
        frame_free(vm_frame_pop(vm));
        vm_collect_garbage(vm);
        
        // Frame1 objects should survive
        for (int i = 0; i < n1; i++) {
            munit_assert_false(boot_is_freed(objs1[i]));
        }
        
        // Frame2 objects should be collected
        for (int i = 0; i < n2; i++) {
            munit_assert_true(boot_is_freed(objs2[i]));
        }
        
        // Cleanup
        free(objs1);
        free(objs2);
        vm_free(vm);
    }
    
    munit_assert_true(boot_all_freed());
});

int main() {
    MunitTest tests[] = {
        munit_test("/unreferenced_freed", test_unreferenced_freed),
        munit_test("/marks_reset", test_marks_reset_after_sweep),
        munit_test("/multiple_cycles", test_multiple_gc_cycles),
        munit_test("/frame_pop_collection", test_frame_pop_enables_collection),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("sweep_phase", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
