#pragma once

typedef struct {
    int x;
    int y;
} coord_t;

// Creates and returns a new coordinate (by value - safe!)
coord_t new_coord(int x, int y);
