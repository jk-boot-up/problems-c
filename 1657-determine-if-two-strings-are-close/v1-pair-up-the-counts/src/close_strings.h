#ifndef CLOSE_STRINGS_H
#define CLOSE_STRINGS_H

#include <stdbool.h>

/* Returns whether word1 becomes word2 by reordering letters and by exchanging two letters everywhere, any number of times. */
bool close_strings(const char *word1, const char *word2);

#endif
