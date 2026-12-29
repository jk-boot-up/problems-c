#ifndef ALL_BINARY_CODES_H
#define ALL_BINARY_CODES_H

#include <stdbool.h>

/* Returns whether all 2^k texts of k zeros and ones are substrings of s, which consists of zeros and ones. */
bool has_all_codes(const char *s, int k);

#endif
