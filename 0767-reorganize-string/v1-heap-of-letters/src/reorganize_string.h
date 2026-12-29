#ifndef REORGANIZE_STRING_H
#define REORGANIZE_STRING_H

/* Returns the letters of s in an order without equal neighbours, or "" if there is none. The caller frees the text. */
char *reorganize_string(const char *s);

#endif
