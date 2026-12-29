#ifndef SCRAMBLE_STRING_H
#define SCRAMBLE_STRING_H

#include <stdbool.h>

/*
 * To scramble a text, cut it into two parts, swap them or not, and do the same with each part. Returns whether s2, which is
 * as long as s1, can be a scrambled s1. Both have only letters from a to z.
 */
bool is_scramble(const char *s1, const char *s2);

#endif
