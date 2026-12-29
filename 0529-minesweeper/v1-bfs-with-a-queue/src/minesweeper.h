#ifndef MINESWEEPER_H
#define MINESWEEPER_H

/*
 * Changes the board after a click on (row, col). 'M' is a hidden mine and 'E' a hidden empty cell. A mine becomes 'X'; an
 * empty cell shows the number of mines around it, or becomes 'B' and also reveals its neighbours if there are none.
 */
void update_board(int m, int n, char board[m][n + 1], int row, int col);

#endif
