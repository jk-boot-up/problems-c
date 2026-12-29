#ifndef INTERLEAVING_STRING_H
#define INTERLEAVING_STRING_H

#include <stdbool.h>

/* Returns whether s3 can be made by mixing s1 and s2 without changing the order inside either of them. */
bool is_interleave(const char *s1, const char *s2, const char *s3);

#endif
