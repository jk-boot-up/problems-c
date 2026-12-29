#ifndef WORD_BREAK_H
#define WORD_BREAK_H

#include <stdbool.h>

/* Returns whether s can be split into words of the dictionary, each usable many times. */
bool word_break(const char *s, char *const *word_dict, int n);

#endif
