#ifndef SUCCESSFUL_PAIRS_H
#define SUCCESSFUL_PAIRS_H

/* Writes to out[i] the number of potions whose product with spells[i] is at least success. */
void successful_pairs(const int *spells, int n, const int *potions, int m, long long success, int *out);

#endif
