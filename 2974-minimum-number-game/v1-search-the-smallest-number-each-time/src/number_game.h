#ifndef NUMBER_GAME_H
#define NUMBER_GAME_H

/*
 * In each round, Alice and then Bob take the smallest number that is left; then Bob and after him Alice append theirs to
 * the result. Writes the result to out; n is even.
 */
void number_game(const int *nums, int n, int *out);

#endif
