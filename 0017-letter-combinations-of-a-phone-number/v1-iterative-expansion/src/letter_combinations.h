#ifndef LETTER_COMBINATIONS_H
#define LETTER_COMBINATIONS_H

#include "vec.h"

/* Returns every text the digits (2 to 9) can stand for on a phone keypad. The caller frees them. */
StrVec letter_combinations(const char *digits);

#endif
