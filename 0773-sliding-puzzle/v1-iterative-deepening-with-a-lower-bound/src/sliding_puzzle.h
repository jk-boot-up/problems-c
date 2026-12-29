#ifndef SLIDING_PUZZLE_H
#define SLIDING_PUZZLE_H

/*
 * A sliding puzzle has the tiles 1 to 5 and an empty square (0). A move exchanges the empty square with a neighbour. Returns
 * the fewest moves to {{1, 2, 3}, {4, 5, 0}}, or -1.
 */
int sliding_puzzle(int board[2][3]);

#endif
