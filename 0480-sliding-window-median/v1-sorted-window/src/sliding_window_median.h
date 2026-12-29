#ifndef SLIDING_WINDOW_MEDIAN_H
#define SLIDING_WINDOW_MEDIAN_H

/* Writes the medians of all n - k + 1 windows of k neighbouring numbers to medians. */
void median_sliding_window(const int *nums, int n, int k, double *medians);

#endif
