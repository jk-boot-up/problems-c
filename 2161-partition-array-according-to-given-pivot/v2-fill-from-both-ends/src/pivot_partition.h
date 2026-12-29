#ifndef PIVOT_PARTITION_H
#define PIVOT_PARTITION_H

/*
 * Writes first the numbers below the pivot, then those equal to it, then the larger ones to out, each group in its old
 * order.
 */
void pivot_array(const int *nums, int n, int pivot, int *out);

#endif
