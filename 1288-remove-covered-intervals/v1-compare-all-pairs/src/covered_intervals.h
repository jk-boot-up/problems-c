#ifndef COVERED_INTERVALS_H
#define COVERED_INTERVALS_H

/* Returns how many of the n different intervals {start, end} are not covered by another one. */
int remove_covered_intervals(int (*intervals)[2], int n);

#endif
