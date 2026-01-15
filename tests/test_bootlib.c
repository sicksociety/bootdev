/**
 * Property tests for bootlib memory tracking
 * 
 * **Feature: bootdev-c-practice, Property 4: Memory Tracking Accuracy**
 * **Validates: Requirements 3.4**
 * 
 * For any sequence of boot_malloc/boot_free calls, boot_all_freed() 
 * SHALL return true if and only if every allocated block has been freed exactly once.
 */

#include <stdlib.h>
#include <time.h>
#include "../include/munit.h"
#include "../include/bootlib.h"

// Property: After allocating N blocks and freeing all N, boot_all_freed() returns true
munit_case(RUN, test_alloc_free_all_returns_freed, {
    // Generate random number of allocations (1-20)
    int n = (munit_rand_int_range(1, 20));
    void **ptrs = malloc(n * sizeof(void *));
    
    // Allocate N blocks
    for (int i = 0; i < n; i++) {
        size_t size = munit_rand_int_range(1, 1024);
        ptrs[i] = boot_malloc(size);
        munit_assert_not_null(ptrs[i], "Allocation should succeed");
    }
    
    // Not all freed yet
    munit_assert_false(boot_all_freed());
    
    // Free all blocks
    for (int i = 0; i < n; i++) {
        boot_free(ptrs[i]);
    }
    
    // Now all should be freed
    munit_assert_true(boot_all_freed());
    
    free(ptrs);
});

// Property: Allocating without freeing means boot_all_freed() returns false
munit_case(RUN, test_alloc_without_free_not_freed, {
    int n = munit_rand_int_range(1, 10);
    void **ptrs = malloc(n * sizeof(void *));
    
    for (int i = 0; i < n; i++) {
        ptrs[i] = boot_malloc(munit_rand_int_range(1, 512));
    }
    
    munit_assert_false(boot_all_freed());
    
    // Cleanup
    for (int i = 0; i < n; i++) {
        boot_free(ptrs[i]);
    }
    free(ptrs);
});

// Property: boot_is_freed correctly tracks individual allocations
munit_case(RUN, test_is_freed_tracks_individual, {
    void *ptr1 = boot_malloc(64);
    void *ptr2 = boot_malloc(128);
    
    munit_assert_false(boot_is_freed(ptr1));
    munit_assert_false(boot_is_freed(ptr2));
    
    boot_free(ptr1);
    munit_assert_true(boot_is_freed(ptr1));
    munit_assert_false(boot_is_freed(ptr2));
    
    boot_free(ptr2);
    munit_assert_true(boot_is_freed(ptr2));
    munit_assert_true(boot_all_freed());
});

// Property: boot_alloc_size tracks total allocated bytes
munit_case(RUN, test_alloc_size_tracking, {
    int initial_size = boot_alloc_size();
    
    size_t size1 = 100;
    size_t size2 = 200;
    
    void *ptr1 = boot_malloc(size1);
    munit_assert_int(boot_alloc_size(), ==, initial_size + (int)size1, "Size should increase");
    
    void *ptr2 = boot_malloc(size2);
    munit_assert_int(boot_alloc_size(), ==, initial_size + (int)size1 + (int)size2, "Size should increase more");
    
    boot_free(ptr1);
    munit_assert_int(boot_alloc_size(), ==, initial_size + (int)size2, "Size should decrease");
    
    boot_free(ptr2);
    munit_assert_int(boot_alloc_size(), ==, initial_size, "Size should return to initial");
});

// Property: calloc tracks allocation correctly
munit_case(RUN, test_calloc_tracking, {
    size_t num = 10;
    size_t size = 8;
    
    void *ptr = boot_calloc(num, size);
    munit_assert_not_null(ptr, "Calloc should succeed");
    munit_assert_false(boot_all_freed());
    
    boot_free(ptr);
    munit_assert_true(boot_all_freed());
});

int main() {
    MunitTest tests[] = {
        munit_test("/alloc_free_all", test_alloc_free_all_returns_freed),
        munit_test("/alloc_without_free", test_alloc_without_free_not_freed),
        munit_test("/is_freed_individual", test_is_freed_tracks_individual),
        munit_test("/alloc_size_tracking", test_alloc_size_tracking),
        munit_test("/calloc_tracking", test_calloc_tracking),
        munit_null_test,
    };

    MunitSuite suite = munit_suite("bootlib", tests);
    return munit_suite_main(&suite, NULL, 0, NULL);
}
