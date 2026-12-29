#ifndef THREE_DIGIT_EVEN_H
#define THREE_DIGIT_EVEN_H

#include "vec.h"

/*
 * Returns all different even numbers from 100 to 999 that can be formed with the n digits, each used at most once, sorted.
 * The caller frees them.
 */
Vec find_even_numbers(const int *digits, int n);

#endif
