#ifndef SPECIAL_BINARY_STRING_H
#define SPECIAL_BINARY_STRING_H

/*
 * A binary string is special if it has as many zeros as ones and no prefix with more zeros. In the special string s, two
 * neighbouring special substrings can be swapped any number of times. Returns the string that is largest as text. The caller
 * frees it.
 */
char *make_largest_special(const char *s);

#endif
