#ifndef FREQUENCY_SORT_H
#define FREQUENCY_SORT_H

/* Writes the numbers (-100 to 100) to out: rare values first, and among equally frequent ones the larger first. */
void frequency_sort(const int *nums, int n, int *out);

#endif
