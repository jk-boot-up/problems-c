#ifndef DUNGEON_GAME_H
#define DUNGEON_GAME_H

/*
 * Each room changes the health of a knight by its number (-1,000 to 1,000); at 0 the knight dies. Ways go only right and
 * down. Returns the smallest health at the start with which the knight gets from the top left to the bottom right room.
 */
int calculate_minimum_hp(int m, int n, int dungeon[m][n]);

#endif
