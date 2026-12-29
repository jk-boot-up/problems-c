#ifndef VISIT_ALL_POINTS_H
#define VISIT_ALL_POINTS_H

/* A step goes to any of the 8 neighbours of a point. Returns the fewest steps to visit the n points in the given order. */
int min_time_to_visit_all_points(int (*points)[2], int n);

#endif
