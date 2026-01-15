#include <stdlib.h>
#include "exercise.h"

// Helper function to allocate a scalar list
int* allocate_scalar_list(int size, int multiplier) {
    int* lst = (int*)malloc(size * sizeof(int));
    if (lst == NULL) {
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        lst[i] = i * multiplier;
    }
    return lst;
}

// TODO: Implement allocate_and_free_lists
// 1. Loop num_lists times
// 2. In each iteration:
//    a. Allocate a list using allocate_scalar_list(list_size, 2)
//    b. Check if allocation failed (NULL) and return current count if so
//    c. FREE the list immediately with free(lst)
// 3. Return num_lists (total successful allocations)
//
// Without freeing, you'd run out of memory after a few iterations!
// With proper freeing, you can allocate thousands of lists.

int allocate_and_free_lists(int num_lists, int list_size) {
    // TODO: Implement this function
    // 1. Loop num_lists times
    // 2. In each iteration:
    //    a. Allocate a list using allocate_scalar_list(list_size, 2)
    //    b. Check if allocation failed (NULL) and return current count if so
    //    c. FREE the list immediately with free(lst)
    // 3. Return num_lists (total successful allocations)
    return 0;
}
