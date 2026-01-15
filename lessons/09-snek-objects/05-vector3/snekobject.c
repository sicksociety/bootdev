#include <stdlib.h>
#include <string.h>

#include "bootlib.h"
#include "snekobject.h"

// TODO: Implement new_snek_vector3
// 1. If any of x, y, or z is NULL, return NULL immediately
// 2. Allocate memory for a snek_object_t using boot_malloc
// 3. If allocation fails, return NULL
// 4. Set kind to VECTOR3
// 5. Set data.v_vector3 to store the x, y, z pointers
//    Hint: Use compound literal: (snek_vector_t){ .x = x, .y = y, .z = z }
// 6. Return the pointer to the new object

snek_object_t *new_snek_vector3(snek_object_t *x, snek_object_t *y, snek_object_t *z) {
    // TODO: Implement this function
    // 1. If any of x, y, or z is NULL, return NULL immediately
    // 2. Allocate memory for a snek_object_t using boot_malloc
    // 3. If allocation fails, return NULL
    // 4. Set kind to VECTOR3
    // 5. Set data.v_vector3 to store the x, y, z pointers
    //    Hint: Use compound literal: (snek_vector_t){ .x = x, .y = y, .z = z }
    // 6. Return the pointer to the new object
    return NULL;
}

// don't touch below this line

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
