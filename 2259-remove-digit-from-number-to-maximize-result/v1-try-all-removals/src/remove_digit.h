#ifndef REMOVE_DIGIT_H
#define REMOVE_DIGIT_H

/*
 * Removes one of the copies of the digit, which occurs at least once, so that the number gets as large as possible. The
 * caller frees the result.
 */
char *remove_digit(const char *number, char digit);

#endif
