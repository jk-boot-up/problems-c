#ifndef ROBOT_COLLISIONS_H
#define ROBOT_COLLISIONS_H

#include "vec.h"

/*
 * Robot i starts at positions[i] (all are different) and moves to the left ('L') or right ('R'). When two meet, the one with
 * less health is removed and the other one loses 1; equal ones are both removed. Returns the healths of the robots that are
 * left, in the order of the input.
 */
Vec survived_robots_healths(const int *positions, const int *healths, const char *directions, int n);

#endif
