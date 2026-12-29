#ifndef SPREADING_FIRE_H
#define SPREADING_FIRE_H

/*
 * Cells are 0 (grass), 1 (fire) or 2 (wall). You walk from the upper left to the lower right cell while the fire spreads to
 * all neighbours each minute; it may reach the goal in the same minute as you, but no other cell. Returns how many minutes
 * you can wait before you start, -1 if you cannot escape, or 1,000,000,000 if there is no limit. m and n are at least 2.
 */
int maximum_minutes(int m, int n, int grid[m][n]);

#endif
