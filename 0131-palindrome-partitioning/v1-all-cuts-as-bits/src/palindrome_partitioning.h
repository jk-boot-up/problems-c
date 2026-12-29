#ifndef PALINDROME_PARTITIONING_H
#define PALINDROME_PARTITIONING_H

#include "vec.h"

/*
 * Returns every way to cut the non-empty s (lowercase letters) into palindromes. A way is one string with '|' at each cut,
 * such as "aa|b". The caller frees them.
 */
StrVec partition(const char *s);

#endif
