#ifndef FAIR_CANDY_SWAP_H
#define FAIR_CANDY_SWAP_H

/*
 * Alice has m boxes of candies, Bob n. Writes the sizes of a box of Alice and one of Bob to out so that both have equally
 * many candies after exchanging them. There is always such a pair.
 */
void fair_candy_swap(const int *alice_sizes, int m, const int *bob_sizes, int n, int out[2]);

#endif
