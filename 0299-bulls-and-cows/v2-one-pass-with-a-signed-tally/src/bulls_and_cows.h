#ifndef BULLS_AND_COWS_H
#define BULLS_AND_COWS_H

/*
 * Returns a hint such as "1A3B": the number of digits of guess at the right place, and of those that occur in secret at
 * another place. The caller frees it.
 */
char *get_hint(const char *secret, const char *guess);

#endif
