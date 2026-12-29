#ifndef WORD_BREAK_II_H
#define WORD_BREAK_II_H

#include "vec.h"

/* Returns all sentences that result from setting spaces into s so that every word is one of the count words. */
StrVec word_break(const char *s, char *const *words, int count);

#endif
