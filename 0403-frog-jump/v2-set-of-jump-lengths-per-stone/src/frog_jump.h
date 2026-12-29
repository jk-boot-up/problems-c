#ifndef FROG_JUMP_H
#define FROG_JUMP_H

#include <stdbool.h>

/*
 * The first jump is 1 long, and each next one at most 1 shorter or longer than the one before. Returns whether the frog can
 * get from the first to the last of the stones, whose positions ascend from 0.
 */
bool can_cross(const int *stones, int n);

#endif
