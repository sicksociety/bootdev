#include <stdlib.h>
#include <string.h>
#include "exercise.h"
#include "bootlib.h"

void swap(void* vp1, void* vp2, size_t size) {
    // TODO: Implement this function
    // 1. Handle edge case: if vp1 == vp2, return early
    // 2. Allocate a temporary buffer using boot_malloc(size)
    // 3. If allocation fails, return
    // 4. Use memcpy to:
    //    - Copy vp1 to temp
    //    - Copy vp2 to vp1
    //    - Copy temp to vp2
    // 5. Free the temporary buffer using boot_free
}
