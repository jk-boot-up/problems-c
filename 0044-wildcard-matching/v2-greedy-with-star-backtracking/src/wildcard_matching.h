#ifndef WILDCARD_MATCHING_H
#define WILDCARD_MATCHING_H

#include <stdbool.h>

/* Returns whether p matches all of s; '?' is any character and '*' is any text, also an empty one. */
bool is_match(const char *s, const char *p);

#endif
