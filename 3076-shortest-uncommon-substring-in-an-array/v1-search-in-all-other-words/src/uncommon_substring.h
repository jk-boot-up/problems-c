#ifndef UNCOMMON_SUBSTRING_H
#define UNCOMMON_SUBSTRING_H

#include "vec.h"

/*
 * Returns for each word its shortest substring (of several the first one in the alphabet) that no other word contains, or "".
 * The caller frees the result.
 */
StrVec shortest_substrings(char *const *words, int n);

#endif
