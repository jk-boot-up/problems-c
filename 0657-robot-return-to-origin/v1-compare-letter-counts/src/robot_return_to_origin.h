#ifndef ROBOT_RETURN_TO_ORIGIN_H
#define ROBOT_RETURN_TO_ORIGIN_H

#include <stdbool.h>

/* moves consists of U, D, L and R for one step up, down, left or right. Returns whether they lead back to the start. */
bool judge_circle(const char *moves);

#endif
