#ifndef ZUMA_GAME_H
#define ZUMA_GAME_H

/*
 * Inserts balls from the hand (at most 5) anywhere into the row on the board (at most 16). Three or more equal balls side by
 * side vanish, again and again. Returns the fewest balls that clear the board, or -1.
 */
int find_min_step(const char *board, const char *hand);

#endif
