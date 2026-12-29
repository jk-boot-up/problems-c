#ifndef BATTLESHIPS_IN_BOARD_H
#define BATTLESHIPS_IN_BOARD_H

/* Ships are straight lines of 'X' that never touch each other; '.' is water. Returns the number of ships. */
int count_battleships(int m, int n, char board[m][n + 1]);

#endif
