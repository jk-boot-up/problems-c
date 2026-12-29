#ifndef ROTATING_THE_BOX_H
#define ROTATING_THE_BOX_H

/*
 * The box contains stones '#', fixed obstacles '*' and empty cells '.'. Turns it to the right by 90 degrees, lets the stones
 * fall down, and writes the result to out.
 */
void rotate_the_box(int m, int n, char box[m][n + 1], char out[n][m + 1]);

#endif
