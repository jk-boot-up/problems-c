#ifndef PARENTHESES_CAN_BE_VALID_H
#define PARENTHESES_CAN_BE_VALID_H

#include <stdbool.h>

/*
 * s consists of parentheses; those with '0' in locked may be turned around. Returns whether all can be matched. Both strings
 * have the same length.
 */
bool can_be_valid(const char *s, const char *locked);

#endif
