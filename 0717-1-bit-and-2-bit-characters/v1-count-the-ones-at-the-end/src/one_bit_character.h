#ifndef ONE_BIT_CHARACTER_H
#define ONE_BIT_CHARACTER_H

#include <stdbool.h>

/*
 * A character is 0, 10 or 11. The n bits end with 0. Returns whether the last character is the one with a single bit.
 */
bool is_one_bit_character(const int *bits, int n);

#endif
