#ifndef COLORED_PIECES_H
#define COLORED_PIECES_H

#include <stdbool.h>

/*
 * Alice may remove an A between two A's, Bob a B between two B's; they take turns, and who cannot move loses. Returns
 * whether Alice, who starts, wins.
 */
bool winner_of_game(const char *colors);

#endif
