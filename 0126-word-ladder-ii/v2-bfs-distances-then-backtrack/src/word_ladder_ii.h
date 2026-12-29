#ifndef WORD_LADDER_II_H
#define WORD_LADDER_II_H

#include "vec.h"

/*
 * All words have the same length; a step changes one letter, and every word after the first one must be in the list of n
 * different words. Returns all shortest ways from begin_word to end_word (two different words), each as one string with
 * spaces between the words, in any order. The caller frees them.
 */
StrVec find_ladders(const char *begin_word, const char *end_word, char *const *words, int n);

#endif
