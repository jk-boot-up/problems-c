#ifndef TOP_K_FREQUENT_WORDS_H
#define TOP_K_FREQUENT_WORDS_H

#include "vec.h"

/* Returns the k most frequent words, the most frequent first; equally frequent words are in alphabetical order. */
StrVec top_k_frequent(char *const *words, int n, int k);

#endif
