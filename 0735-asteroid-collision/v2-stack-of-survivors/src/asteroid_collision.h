#ifndef ASTEROID_COLLISION_H
#define ASTEROID_COLLISION_H

#include "vec.h"

/*
 * Each asteroid has a size and flies right (positive) or left (negative). When two meet, the smaller one is destroyed, or
 * both if they are equal. Returns those that remain; the caller frees them.
 */
Vec asteroid_collision(const int *asteroids, int n);

#endif
