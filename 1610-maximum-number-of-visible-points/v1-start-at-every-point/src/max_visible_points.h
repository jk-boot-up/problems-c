#ifndef MAX_VISIBLE_POINTS_H
#define MAX_VISIBLE_POINTS_H

/*
 * From (x, y), you see everything within the given angle (in degrees) and can turn around. Returns the largest number of
 * points visible at once; points at your own place are always visible.
 */
int visible_points(int (*points)[2], int n, int angle, int x, int y);

#endif
