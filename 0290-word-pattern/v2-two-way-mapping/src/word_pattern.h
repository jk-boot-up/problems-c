#ifndef WORD_PATTERN_H
#define WORD_PATTERN_H

#include <stdbool.h>

/* Returns whether the words of s follow the pattern, one word per letter and one letter per word. */
bool word_pattern(const char *pattern, const char *s);

#endif
