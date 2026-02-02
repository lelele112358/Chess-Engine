//***************************************************************
// File: util.c
// Description:
//   Implements small portable helper functions.
// Notes:
//   - Keeps parsing and string helpers centralized
//***************************************************************

#include "util.h"
#include <string.h>
#include <stdlib.h>

// Function: clampi
// Parameters:
//   int x - input value
//   int lo - minimum
//   int hi - maximum
// Output:
//   The clamped value.
// Notes:
//   - Returns lo if x < lo, hi if x > hi
int clampi(int x, int lo, int hi) {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

// Function: str_startswith
// Parameters:
//   const char* s - string
//   const char* prefix - prefix
// Output:
//   Nonzero if s starts with prefix; 0 otherwise.
// Notes:
//   - Uses strncmp with prefix length
int str_startswith(const char* s, const char* prefix) {
    return strncmp(s, prefix, strlen(prefix)) == 0;
}

// Function: trim_newline
// Parameters:
//   char* s - mutable string buffer
// Output:
//   None
// Notes:
//   - Strips trailing '\n' and '\r' characters
void trim_newline(char* s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) {
        s[n - 1] = '\0';
        n--;
    }
}

// Function: parse_int
// Parameters:
//   const char* s - input string
//   int* out - output int
// Output:
//   true if parse succeeded; false otherwise.
// Notes:
//   - Accepts leading whitespace and +/-
//   - Fails if no digits were parsed
bool parse_int(const char* s, int* out) {
    if (!s || !*s) return false;
    char* end = NULL;
    long v = strtol(s, &end, 10);
    if (end == s) return false;
    *out = (int)v;
    return true;
}
