#ifndef PARTITION_K_SUBSETS_H
#define PARTITION_K_SUBSETS_H

#include <stdbool.h>

/* Returns whether the numbers (all >= 1) can be split into k groups with equal sums. */
bool can_partition_k_subsets(const int *nums, int n, int k);

#endif
