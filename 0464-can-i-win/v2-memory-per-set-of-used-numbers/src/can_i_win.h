#ifndef CAN_I_WIN_H
#define CAN_I_WIN_H

#include <stdbool.h>

/*
 * Two players take turns to choose one of the numbers from 1 to max_choosable <= 20, each only once; who first brings the
 * sum to at least the desired total wins. Returns whether the first player can force a win.
 */
bool can_i_win(int max_choosable, int desired_total);

#endif
