#ifndef HAPPY_PREFIX_H
#define HAPPY_PREFIX_H

/* Returns the longest prefix of s, except s itself, that is also a suffix; it can be empty. The caller frees it. */
char *longest_prefix(const char *s);

#endif
