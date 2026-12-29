#ifndef WORDS_IN_WORDS_H
#define WORDS_IN_WORDS_H

#include "vec.h"

/* Returns copies of all words (small letters, all different) that are a substring of another word. The caller frees them. */
StrVec string_matching(char *const *words, int n);

#endif
