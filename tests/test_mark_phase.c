/**
 * Property tests for mark phase of garbage collection
 * 
 * **Feature: bootdev-c-practice, Property: All reachable objects are marked for any object graph**
 * **Validates: Requirements 3.1, 6.4**
 * 
 * For any set of objects referenced by stack frames, after calling mark(),
 * all directly referenced objects SHALL have is_marked = true.
 */

#include <stdlib.h>
#include <assert.h>
#include "../include/munit.h"
#include "../include/bootlib.h"

// Include the mark-sweep implementation from lesson 08-mark
#include "../lessons/11-mark-sweep/08-mark/stack.h"
#include "../lessons/11-mark-sweep/08-mark/snekobject.h"
#include "../lessons/11-mark-sweep/08-mark/vm.h"
#include "../lessons/11-mark-sweep/08-mark/sneknew.h"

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

// Property: All objects referenced by a frame are marked after mark()
munit_case(RUN, test_all_referenced_objects_marked, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        vm_t *vm = vm_new();
        munit_assert_not_null(vm, "VM allocation should succeed");
        
        frame_t *frame = vm_new_frame(vm);
        munit_assert_not_null(frame, "Frame allocation should succeed");
        
        // Generate random number of objects (1-20)
        int n = munit_rand_int_range(1, 20);
        snek_object_t **objects = malloc(n * sizeof(snek_object_t*));
        
        // Create objects and reference them from the frame
        for (int i = 0; i < n; i++) {
            objects[i] = create_random_object(vm);
            munit_assert_not_null(objects[i], "Object allocation should succeed");
            frame_reference_object(frame, objects[i]);
        }
        
        // Run mark phase
        mark(vm);
        
        // Verify all referenced objects are marked
        for (int i = 0; i < n; i++) {
            munit_assert_true(objects[i]->is_marked);
        }
        
        // Cleanup
        free(objects);
        vm_free(vm);
    }
    
    munit_assert_true(boot_all_freed());
});

// Property: Unreferenced objects are NOT marked after mark()
munit_case(RUN, test_unreferenced_objects_not_marked, {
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
        
        // Create unreferenced objects (just tracked by VM, not by frame)
        for (int i = 0; i < n_unreferenced; i++) {
            unreferenced[i] = create_random_object(vm);
            // NOT adding to frame references
        }
        
        // Run mark phase
        mark(vm);
        
        // Verify referenced objects are marked
        for (int i = 0; i < n_referenced; i++) {
            munit_assert_true(referenced[i]->is_marked);
        }
        
        // Verify unreferenced objects are NOT marked
        for (int i = 0; i < n_unreferenced; i++) {
            munit_assert_false(unreferenced[i]->is_marked);
        }
        
        // Cleanup
        free(referenced);
        free(unreferenced);
        vm_free(vm);
    }
    
    munit_assert_true(boot_all_freed());
});

// Property: Objects referenced by multiple frames are all marked
munit_case(RUN, test_multiple_frames_all_marked, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        vm_t *vm = vm_new();
        munit_assert_not_null(vm, "VM allocation should succeed");
        
        // Generate random number of frames (2-5)
        int n_frames = munit_rand_int_range(2, 5);
        frame_t **frames = malloc(n_frames * sizeof(frame_t*));
        
        // Create frames
        for (int i = 0; i < n_frames; i++) {
            frames[i] = vm_new_frame(vm);
            munit_assert_not_null(frames[i], "Frame allocation should succeed");
        }
        
        // Track all objects we create
        int total_objects = 0;
        snek_object_t **all_objects = malloc(100 * sizeof(snek_object_t*));
        
        // Add random objects to each frame
        for (int f = 0; f < n_frames; f++) {
            int n_objects = munit_rand_int_range(1, 5);
            for (int i = 0; i < n_objects; i++) {
                snek_object_t *obj = create_random_object(vm);
                frame_reference_object(frames[f], obj);
                all_objects[total_objects++] = obj;
            }
        }
        
        // Run mark phase
        mark(vm);
        
        // Verify all referenced objects are marked
        for (int i = 0; i < total_objects; i++) {
            munit_assert_true(all_objects[i]->is_marked);
        }
        
        // Cleanup
        free(frames);
        free(all_objects);
        vm_free(vm);
    }
    
    munit_assert_true(boot_all_freed());
});

// Property: Empty frames result in no objects being marked
munit_case(RUN, test_empty_frames_no_marks, {
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        vm_t *vm = vm_new();
        munit_assert_not_null(vm, "VM allocation should succeed");
        
        // Create some empty frames
        int n_frames = munit_rand_int_range(1, 5);
        for (int i = 0; i < n_frames; i++) {
            vm_new_frame(vm);
        }
        
        // Create some objects but don't reference them
        int n_objects = munit_rand_int_range(1, 10);
        snek_object_t **objects = malloc(n_objects * sizeof(snek_object_t*));
        for (int i = 0; i < n_objects; i++) {
            objects[i] = create_random_object(vm);
        }
        
        // Run mark phase
        mark(vm);
        
        // Verify no objects are marked
        for (int i = 0; i < n_objects; i++) {
            munit_assert_false(objects[i]->is_marked);
        }
        
        // Cleanup
        free(objects);
        vm_free(vm);
    }
    
    munit_assert_true(boot_all_freed());
});

int main() {
    MunitTest tests[] = {
        munit_test("/all_referenced_marked", test_all_referenced_objects_marked),
        munit_test("/unreferenced_not_marked", test_unreferenced_objects_not_marked),
        munit_test("/multiple_frames_marked", test_multiple_frames_all_marked),
        munit_test("/empty_frames_no_marks", test_empty_frames_no_marks),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("mark_phase", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
