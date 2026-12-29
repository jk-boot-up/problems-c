#ifndef PALINDROME_PAIRS_H
#define PALINDROME_PAIRS_H

#include "vec.h"

/* The n words are all different. Returns all pairs [i, j], in any order, for which words[i] + words[j] is a palindrome. */
Vec2 palindrome_pairs(char *const *words, int n);

#endif
