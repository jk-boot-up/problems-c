#ifndef LARGEST_CAKE_PIECE_H
#define LARGEST_CAKE_PIECE_H

/*
 * A cake of height h and width w is cut at the given distances from the top (m cuts) and from the left (n cuts). Returns the
 * area of the largest piece modulo 1,000,000,007.
 */
int max_area(int h, int w, const int *horizontal_cuts, int m, const int *vertical_cuts, int n);

#endif
