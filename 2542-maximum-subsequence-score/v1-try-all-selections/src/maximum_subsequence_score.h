#ifndef MAXIMUM_SUBSEQUENCE_SCORE_H
#define MAXIMUM_SUBSEQUENCE_SCORE_H

/* Chooses k indices; the score is the sum of their nums1 times the smallest of their nums2. Returns the best score. */
long long max_score(const int *nums1, const int *nums2, int n, int k);

#endif
