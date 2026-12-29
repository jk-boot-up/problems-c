#ifndef SHIFTING_LETTERS_H
#define SHIFTING_LETTERS_H

/*
 * Each of the count shifts {start, end, direction} moves the letters from start to end by one step, forward for 1 and
 * backward for 0; 'a' follows 'z'. Returns the final string, which the caller frees.
 */
char *shifting_letters(const char *s, int (*shifts)[3], int count);

#endif
