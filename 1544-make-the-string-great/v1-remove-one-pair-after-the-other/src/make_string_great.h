#ifndef MAKE_STRING_GREAT_H
#define MAKE_STRING_GREAT_H

/*
 * Removes neighbours that are the same letter, once small and once capital, until there are none left. Returns what remains;
 * the caller frees it.
 */
char *make_good(const char *s);

#endif
