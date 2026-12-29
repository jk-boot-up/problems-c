#ifndef FIND_ALL_ANAGRAMS_H
#define FIND_ALL_ANAGRAMS_H

#include "vec.h"

/* Returns every index of s where a rearrangement of p begins (lowercase letters). The caller frees them. */
Vec find_anagrams(const char *s, const char *p);

#endif
