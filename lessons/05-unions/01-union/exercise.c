#include <stdio.h>
#include "exercise.h"

// TODO: Implement format_object
// 
// Use a switch statement on obj.kind to determine the type:
// - If INTEGER: sprintf(buffer, "int:%d", obj.data.v_int)
// - If STRING: sprintf(buffer, "string:%s", obj.data.v_string)
//
// Example:
// switch (obj.kind) {
//     case INTEGER:
//         sprintf(buffer, "int:%d", obj.data.v_int);
//         break;
//     case STRING:
//         // ... handle string case
//         break;
// }

void format_object(snek_object_t obj, char* buffer) {
    // TODO: Implement this function
    // Use a switch statement on obj.kind to determine the type:
    // - If INTEGER: sprintf(buffer, "int:%d", obj.data.v_int)
    // - If STRING: sprintf(buffer, "string:%s", obj.data.v_string)
}

// -----------------------------------------
// Helper functions (don't modify these)

snek_object_t new_integer(int i) {
    return (snek_object_t) {
        .kind = INTEGER,
        .data = { .v_int = i }
    };
}

snek_object_t new_string(char* str) {
    return (snek_object_t) {
        .kind = STRING,
        .data = { .v_string = str }
    };
}
