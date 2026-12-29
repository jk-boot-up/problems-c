#ifndef BUDDY_STRINGS_H
#define BUDDY_STRINGS_H

#include <stdbool.h>

/* Returns whether swapping the letters at exactly two different indices of s gives goal. */
bool buddy_strings(const char *s, const char *goal);

#endif
