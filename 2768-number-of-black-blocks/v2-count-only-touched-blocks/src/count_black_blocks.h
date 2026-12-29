#ifndef COUNT_BLACK_BLOCKS_H
#define COUNT_BLACK_BLOCKS_H

/* The count cells {x, y} of an m x n grid are black. Writes to blocks[i] how many of the 2 x 2 blocks have i black cells. */
void count_black_blocks(int m, int n, int (*cells)[2], int count, long long blocks[5]);

#endif
