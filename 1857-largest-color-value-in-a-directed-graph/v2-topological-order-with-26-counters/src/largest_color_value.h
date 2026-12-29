#ifndef LARGEST_COLOR_VALUE_H
#define LARGEST_COLOR_VALUE_H

/*
 * Node i has the color colors[i], a small letter; the m edges have a direction. Returns the largest number of nodes with the
 * same color on a path, or -1 if there is a cycle.
 */
int largest_path_value(const char *colors, int (*edges)[2], int m);

#endif
