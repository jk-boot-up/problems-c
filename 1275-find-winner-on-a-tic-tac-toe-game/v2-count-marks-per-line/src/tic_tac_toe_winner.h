#ifndef TIC_TAC_TOE_WINNER_H
#define TIC_TAC_TOE_WINNER_H

/* The players A and B put their marks in turn on the n fields {row, column}. Returns "A", "B", "Draw" or "Pending". */
const char *tictactoe(int (*moves)[2], int n);

#endif
