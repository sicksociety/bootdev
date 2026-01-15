#include "bootlib.h"
#include "snekobject.h"

// TODO: Implement snek_object_free
// Free the object and any associated data based on its kind:
// - INTEGER, FLOAT: No extra cleanup needed
// - STRING: Free the string data (obj->data.v_string)
// - VECTOR3: Don't free components (they're separate tracked objects)
// - ARRAY: Free the elements array (obj->data.v_array.elements)
// Always free the object itself at the end

void snek_object_free(snek_object_t *obj) {
    // Your implementation here
}
