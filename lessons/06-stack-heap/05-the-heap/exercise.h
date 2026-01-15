#pragma once

// Creates a greeting string on the heap
// Caller is responsible for freeing the returned memory!
// 
// Parameters:
//   greeting - The greeting word (e.g., "Hello")
//   name - The name to greet (e.g., "Alice")
//   size - Maximum size of the output buffer
//
// Returns: Heap-allocated string combining greeting and name
char* get_full_greeting(char* greeting, char* name, int size);
