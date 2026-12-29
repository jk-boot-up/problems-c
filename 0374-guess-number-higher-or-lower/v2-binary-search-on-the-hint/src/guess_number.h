#ifndef GUESS_NUMBER_H
#define GUESS_NUMBER_H

/* The game: returns -1 if num is too high, 1 if it is too low and 0 if it is the number. */
typedef int (*Guess)(int num);

/* Finds the secret number from 1 to n. */
int guess_number(int n, Guess guess);

#endif
