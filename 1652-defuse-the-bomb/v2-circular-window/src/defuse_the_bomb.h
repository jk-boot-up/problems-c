#ifndef DEFUSE_THE_BOMB_H
#define DEFUSE_THE_BOMB_H

/*
 * The n numbers stand in a circle. Writes to out[i] the sum of the k numbers after number i, or of the -k numbers before it
 * if k is negative. |k| < n.
 */
void decrypt(const int *code, int n, int k, int *out);

#endif
