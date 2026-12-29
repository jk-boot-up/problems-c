#ifndef MOVE_ALL_BALLS_H
#define MOVE_ALL_BALLS_H

/*
 * A '1' in boxes is a box with one ball; one operation moves a ball to a neighbouring box. Writes for each box the fewest
 * operations to bring all balls there to out.
 */
void min_operations(const char *boxes, int *out);

#endif
