#ifndef DETONATE_BOMBS_H
#define DETONATE_BOMBS_H

/*
 * A bomb {x, y, r} also sets off all bombs whose centre is at most r away. Returns the largest number of bombs that go off
 * after setting off a single one.
 */
int maximum_detonation(int (*bombs)[3], int n);

#endif
