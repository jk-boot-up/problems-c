#ifndef FIND_SUM_PAIRS_H
#define FIND_SUM_PAIRS_H

/* Two arrays; the object keeps copies of them. Release it with find_sum_pairs_free. */
typedef struct FindSumPairs FindSumPairs;

FindSumPairs *find_sum_pairs_create(const int *nums1, int m, const int *nums2, int n);
/* Adds val to nums2[index]. */
void find_sum_pairs_add(FindSumPairs *p, int index, int val);
/* Returns the number of pairs (i, j) with nums1[i] + nums2[j] == total. */
int find_sum_pairs_count(const FindSumPairs *p, int total);
void find_sum_pairs_free(FindSumPairs *p);

#endif
