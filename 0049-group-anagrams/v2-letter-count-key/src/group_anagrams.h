#ifndef GROUP_ANAGRAMS_H
#define GROUP_ANAGRAMS_H

#include "vec.h"

/* Groups the indices of the strings that are anagrams of each other. The caller frees the groups. */
Vec2 group_anagrams(char *const *strs, int n);

#endif
