#ifndef FLOOD_FILL_H
#define FLOOD_FILL_H

/* Gives the new color to the cell (sr, sc) and to all cells of the same color that are joined with it. */
void flood_fill(int m, int n, int image[m][n], int sr, int sc, int color);

#endif
