#ifndef FURTHEST_BUILDING_H
#define FURTHEST_BUILDING_H

/*
 * Going to a higher building costs one ladder, or as many bricks as the difference. Returns the index of the last of the n
 * buildings that can be reached.
 */
int furthest_building(const int *heights, int n, int bricks, int ladders);

#endif
