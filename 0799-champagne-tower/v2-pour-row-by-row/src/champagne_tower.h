#ifndef CHAMPAGNE_TOWER_H
#define CHAMPAGNE_TOWER_H

/*
 * Glasses form a pyramid with row + 1 glasses in each row; a full one overflows to equal parts into the two below it. Returns
 * how full (0 to 1) a glass is after pouring that many cups into the top glass.
 */
double champagne_tower(int poured, int query_row, int query_glass);

#endif
