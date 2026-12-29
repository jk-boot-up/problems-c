#ifndef SUBSTRING_CONCATENATION_H
#define SUBSTRING_CONCATENATION_H

#include "vec.h"

/* Returns, in increasing order, every index where all the words (of equal length) appear back to back. The caller frees it. */
Vec find_substring(const char *s, char *const *words, int k);

#endif
