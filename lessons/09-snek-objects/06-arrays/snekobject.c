#include <stdlib.h>
#include <string.h>

#include "bootlib.h"
#include "snekobject.h"

// TODO: Implement new_snek_array
// 1. Allocate memory for a snek_object_t using boot_malloc
// 2. If allocation fails, return NULL
// 3. Allocate the elements array using boot_calloc(size, sizeof(snek_object_t *))
//    - calloc initializes all pointers to NULL
// 4. If elements allocation fails, free the object and return NULL
// 5. Set kind to ARRAY
// 6. Set data.v_array with size and elements
//    Hint: Use compound literal: (snek_array_t){ .size = size, .elements = arr }
// 7. Return the pointer to the new object

snek_object_t *new_snek_array(size_t size) {
    // TODO: Implement this function
    // 1. Allocate memory for a snek_object_t using boot_malloc
    // 2. If allocation fails, return NULL
    // 3. Allocate the elements array using boot_calloc(size, sizeof(snek_object_t *))
    //    - calloc initializes all pointers to NULL
    // 4. If elements allocation fails, free the object and return NULL
    // 5. Set kind to ARRAY
    // 6. Set data.v_array with size and elements
    //    Hint: Use compound literal: (snek_array_t){ .size = size, .elements = arr }
    // 7. Return the pointer to the new object
    return NULL;
}

// don't touch below this line

snek_object_t *new_snek_vector3(snek_object_t *x, snek_object_t *y, snek_object_t *z) {
    if (x == NULL || y == NULL || z == NULL) return NULL;

    snek_object_t *obj = boot_malloc(sizeof(snek_object_t));
    if (obj == NULL) return NULL;

    obj->kind = VECTOR3;
    obj->data.v_vector3 = (snek_vector_t){ .x = x, .y = y, .z = z };
    return obj;
}

snek_object_t *new_snek_integer(int value) {
    snek_object_t *obj = boot_malloc(sizeof(snek_object_t));
    if (obj == NULL) return NULL;

    obj->kind = INTEGER;
    obj->data.v_int = value;
    return obj;
}

snek_object_t *new_snek_float(float value) {
    snek_object_t *obj = boot_malloc(sizeof(snek_object_t));
    if (obj == NULL) return NULL;

    obj->kind = FLOAT;
    obj->data.v_float = value;
    return obj;
}

snek_object_t *new_snek_string(char *value) {
    snek_object_t *obj = boot_malloc(sizeof(snek_object_t));
    if (obj == NULL) return NULL;

    size_t len = strlen(value);
    char *dst = boot_malloc(len + 1);
    if (dst == NULL) {
        boot_free(obj);
        return NULL;
    }

    strcpy(dst, value);
    obj->kind = STRING;
    obj->data.v_string = dst;
    return obj;
}
