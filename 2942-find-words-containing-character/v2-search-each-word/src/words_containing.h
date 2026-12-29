#ifndef WORDS_CONTAINING_H
#define WORDS_CONTAINING_H

#include "vec.h"

/* Returns the indices of the words that contain the letter x. The caller frees the result. */
Vec find_words_containing(char *const *words, int n, char x);

#endif
