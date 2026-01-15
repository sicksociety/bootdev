#pragma once

// Sum of 0 to n-1 using stack-allocated array
int stack_sum(int n);

// Returns "stack" or "heap" - which is more performant for local variables?
const char* get_stack_vs_heap_answer(void);
