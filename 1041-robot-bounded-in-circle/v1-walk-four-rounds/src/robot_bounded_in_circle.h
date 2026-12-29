#ifndef ROBOT_BOUNDED_IN_CIRCLE_H
#define ROBOT_BOUNDED_IN_CIRCLE_H

#include <stdbool.h>

/*
 * A robot repeats the instructions forever: 'G' is a step, 'L' and 'R' are quarter turns. Returns whether it always stays
 * within some circle.
 */
bool is_robot_bounded(const char *instructions);

#endif
