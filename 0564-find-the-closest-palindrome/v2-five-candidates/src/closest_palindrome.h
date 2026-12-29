#ifndef CLOSEST_PALINDROME_H
#define CLOSEST_PALINDROME_H

/*
 * Returns the palindrome closest to the number n (up to 18 digits) that is not n itself; of two equally close ones the
 * smaller one. The caller frees the result.
 */
char *nearest_palindromic(const char *n);

#endif
