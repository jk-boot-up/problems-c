#ifndef CLEAR_DIGITS_H
#define CLEAR_DIGITS_H

/*
 * Deletes the first digit together with the closest letter on its left, until there is no digit left. The caller frees the
 * result.
 */
char *clear_digits(const char *s);

#endif
