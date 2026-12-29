#ifndef UNIVERSAL_WORDS_H
#define UNIVERSAL_WORDS_H

#include "vec.h"

/*
 * Returns copies of all words of words1 (m words) that contain every letter of each word of words2 (n words) at least as
 * often as this word does. The caller frees them.
 */
StrVec word_subsets(char *const *words1, int m, char *const *words2, int n);

#endif
