#ifndef MISSING_ROLLS_H
#define MISSING_ROLLS_H

#include <stdbool.h>

/*
 * n of n + m dice rolls are missing; the average of all rolls is mean. Writes possible values of the missing ones to out, or
 * returns false if there are none.
 */
bool missing_rolls(const int *rolls, int m, int mean, int n, int *out);

#endif
