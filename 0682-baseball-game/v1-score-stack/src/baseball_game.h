#ifndef BASEBALL_GAME_H
#define BASEBALL_GAME_H

/*
 * Each operation is a new score, "+" (sum of the last two scores), "D" (twice the last score) or "C" (delete the last
 * score). Returns the sum of all scores at the end.
 */
int cal_points(char *const *operations, int n);

#endif
