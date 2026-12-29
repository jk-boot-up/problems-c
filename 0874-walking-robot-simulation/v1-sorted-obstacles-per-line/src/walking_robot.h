#ifndef WALKING_ROBOT_H
#define WALKING_ROBOT_H

/*
 * A robot starts at (0, 0) and looks to the north. The command -2 turns it left, -1 right, and 1 to 9 are steps forward; it
 * stops in front of an obstacle. Returns the largest squared distance from the start it has after a command.
 */
int robot_sim(const int *commands, int n, int (*obstacles)[2], int count);

#endif
