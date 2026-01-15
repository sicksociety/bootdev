#pragma once

// Enum to track what type of data is stored
typedef enum SnekObjectKind {
    INTEGER,
    STRING,
} snek_object_kind_t;

// Union that can hold either an int or a string pointer
typedef union SnekObjectData {
    int v_int;
    char* v_string;
} snek_object_data_t;

// Tagged union: combines the tag (kind) with the data (union)
typedef struct SnekObject {
    snek_object_kind_t kind;
    snek_object_data_t data;
} snek_object_t;

// Helper functions to create objects (already implemented)
snek_object_t new_integer(int i);
snek_object_t new_string(char* str);

// TODO: You need to implement this function
void format_object(snek_object_t obj, char* buffer);
