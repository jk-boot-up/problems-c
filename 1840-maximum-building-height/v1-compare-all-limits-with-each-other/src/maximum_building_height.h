#ifndef MAXIMUM_BUILDING_HEIGHT_H
#define MAXIMUM_BUILDING_HEIGHT_H

/*
 * n buildings stand in a row; the first has height 0, and neighbours differ by at most 1. Each of the count restrictions
 * {building, height} limits one building. Returns the largest possible height.
 */
int max_building(int n, int (*restrictions)[2], int count);

#endif
