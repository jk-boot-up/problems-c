#ifndef SMALLEST_STRING_WITH_SWAPS_H
#define SMALLEST_STRING_WITH_SWAPS_H

/*
 * The letters at the two indices of each pair may be swapped any number of times. Returns the smallest text that can be
 * reached; the caller frees it.
 */
char *smallest_string_with_swaps(const char *s, int (*pairs)[2], int count);

#endif
