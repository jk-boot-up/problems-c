#ifndef MIN_COST_CONNECT_POINTS_H
#define MIN_COST_CONNECT_POINTS_H

/* Joining two points costs |x1 - x2| + |y1 - y2|. Returns the lowest cost of joining all of them. */
int min_cost_connect_points(int (*points)[2], int n);

#endif
