#ifndef TWENTY_ONE_GAME_H
#define TWENTY_ONE_GAME_H

/*
 * A player starts with 0 points and draws numbers from 1 to max_pts, all equally likely, while having fewer than k points.
 * Returns the probability to end with at most n points (0 <= k <= n).
 */
double new_21_game(int n, int k, int max_pts);

#endif
