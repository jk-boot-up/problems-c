#ifndef REGULAR_EXPRESSION_MATCHING_H
#define REGULAR_EXPRESSION_MATCHING_H

#include <stdbool.h>

/* Returns whether p matches all of s; '.' is any character and 'x*' is any number of x. */
bool is_match(const char *s, const char *p);

#endif
