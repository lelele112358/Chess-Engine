//***************************************************************
// File: util.h
// Description:
//   Small portable utilities used across the engine.
// Notes:
//   - Keep this tiny and dependency-free
//***************************************************************

#pragma once
#include <stdbool.h>

// Function: clampi
// Parameters:
//   int x - input
//   int lo - min
//   int hi - max
// Output:
//   clamped int
// Notes:
//   - Useful for evaluation and time management
int clampi(int x, int lo, int hi);

// Function: str_startswith
// Parameters:
//   const char* s - string
//   const char* prefix - prefix
// Output:
//   nonzero if s starts with prefix
// Notes:
//   - Uses strncmp
int str_startswith(const char* s, const char* prefix);

// Function: trim_newline
// Parameters:
//   char* s - string buffer
// Output:
//   None
// Notes:
//   - Removes trailing \n and \r
void trim_newline(char* s);

// Function: parse_int
// Parameters:
//   const char* s - string
//   int* out - parsed integer
// Output:
//   true if parsed
// Notes:
//   - Uses strtol internally
bool parse_int(const char* s, int* out);
