#ifndef MAXIMIZE_DISTANCE_H
#define MAXIMIZE_DISTANCE_H

/* 1 is a taken seat, 0 a free one; there is at least one of each. Returns the largest distance of a free seat to its next person. */
int max_dist_to_closest(const int *seats, int n);

#endif
