#ifndef ALIEN_DICTIONARY_H
#define ALIEN_DICTIONARY_H

#include <stdbool.h>

/* order lists the 26 small letters in the order of another alphabet. Returns whether the n words are sorted by it. */
bool is_alien_sorted(char *const *words, int n, const char *order);

#endif
