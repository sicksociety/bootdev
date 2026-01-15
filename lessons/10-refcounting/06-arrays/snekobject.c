#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "bootlib.h"
#include "snekobject.h"

// TODO: Modify snek_array_set to handle refcounting
// 1. If there's an existing element at the index, decrement its refcount
// 2. Set the new element
// 3. Increment the new element's refcount

bool snek_array_set(snek_object_t *array, size_t index, snek_object_t *value) {
    // TODO: Modify to handle refcounting
    // 1. If there's an existing element at the index, decrement its refcount
    // 2. Set the new element
    // 3. Increment the new element's refcount
    if (array == NULL || value == NULL) return false;
    if (array->kind != ARRAY) return false;
    if (index >= array->data.v_array.size) return false;

    // TODO: If there's an existing element, decrement its refcount
    
    array->data.v_array.elements[index] = value;
    
    // TODO: Increment the new element's refcount
    
    return true;
}

// TODO: Modify refcount_free to handle ARRAY
// 1. Decrement refcount of all elements in the array
// 2. Free the elements array itself
// 3. Then free the object (already done at the end)

void refcount_free(snek_object_t *obj) {
    // TODO: Implement this function
    // Handle each type:
    // - INTEGER/FLOAT: just free the object
    // - STRING: free the string data, then the object
    // - VECTOR3: decrement refcount of x, y, z, then free the object
    // - ARRAY: decrement refcount of all elements, free elements array, then free object
}

// don't touch below this line

snek_object_t *snek_array_get(snek_object_t *array, size_t index) {
    if (array == NULL) return NULL;
    if (array->kind != ARRAY) return NULL;
    if (index >= array->data.v_array.size) return NULL;

    return array->data.v_array.elements[index];
}

void refcount_inc(snek_object_t *obj) {
    if (obj == NULL) return;
    obj->refcount++;
}

void refcount_dec(snek_object_t *obj) {
    if (obj == NULL) return;
    obj->refcount--;
    if (obj->refcount == 0) {
        refcount_free(obj);
    }
}

snek_object_t *_new_snek_object(void) {
    snek_object_t *obj = boot_calloc(1, sizeof(snek_object_t));
    if (obj == NULL) return NULL;
    obj->refcount = 1;
    return obj;
}

snek_object_t *new_snek_array(size_t size) {
    snek_object_t *obj = _new_snek_object();
    if (obj == NULL) return NULL;

    snek_object_t **elements = boot_calloc(size, sizeof(snek_object_t *));
    if (elements == NULL) {
        boot_free(obj);
        return NULL;
    }

    obj->kind = ARRAY;
    obj->data.v_array = (snek_array_t){ .size = size, .elements = elements };
    return obj;
}

snek_object_t *new_snek_vector3(snek_object_t *x, snek_object_t *y, snek_object_t *z) {
    if (x == NULL || y == NULL || z == NULL) return NULL;

    snek_object_t *obj = _new_snek_object();
    if (obj == NULL) return NULL;

    obj->kind = VECTOR3;
    obj->data.v_vector3 = (snek_vector_t){ .x = x, .y = y, .z = z };
    refcount_inc(x);
    refcount_inc(y);
    refcount_inc(z);
    return obj;
}

snek_object_t *new_snek_integer(int value) {
    snek_object_t *obj = _new_snek_object();
    if (obj == NULL) return NULL;

    obj->kind = INTEGER;
    obj->data.v_int = value;
    return obj;
}

snek_object_t *new_snek_float(float value) {
    snek_object_t *obj = _new_snek_object();
    if (obj == NULL) return NULL;

    obj->kind = FLOAT;
    obj->data.v_float = value;
    return obj;
}

snek_object_t *new_snek_string(char *value) {
    snek_object_t *obj = _new_snek_object();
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

int snek_length(snek_object_t *obj) {
    if (obj == NULL) return -1;

    switch (obj->kind) {
        case INTEGER:
        case FLOAT:
            return 1;
        case STRING:
            return (int)strlen(obj->data.v_string);
        case VECTOR3:
            return 3;
        case ARRAY:
            return (int)obj->data.v_array.size;
        default:
            return -1;
    }
}
