#ifndef NON_OVERLAPPING_INTERVALS_H
#define NON_OVERLAPPING_INTERVALS_H

/* Returns the fewest intervals {start, end} to remove so that the others do not overlap; touching is allowed. */
int erase_overlap_intervals(int (*intervals)[2], int n);

#endif
