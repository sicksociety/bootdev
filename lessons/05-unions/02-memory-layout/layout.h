#pragma once

// TODO: Define a union called 'val_or_err_t' with:
// - int value
// - unsigned int err
//
// Example:
// typedef union {
//     int member1;
//     unsigned int member2;
// } my_union_t;

typedef union {
    int value;
    unsigned int err;
} val_or_err_t;

// Returns the 'err' member after setting 'value' to the given int
unsigned int get_value_as_err(int value);

// Returns the 'value' member after setting 'err' to the given unsigned int
int get_err_as_value(unsigned int err);
