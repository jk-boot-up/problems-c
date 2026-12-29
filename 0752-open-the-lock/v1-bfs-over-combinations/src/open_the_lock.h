#ifndef OPEN_THE_LOCK_H
#define OPEN_THE_LOCK_H

/*
 * A lock with four digits shows "0000"; one move turns one digit by one step, and 9 is next to 0. Returns the fewest moves
 * to the target without ever showing one of the n deadends, or -1.
 */
int open_lock(char *const *deadends, int n, const char *target);

#endif
