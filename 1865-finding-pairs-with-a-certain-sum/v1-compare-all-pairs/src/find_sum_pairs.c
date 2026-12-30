#include "find_sum_pairs.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

struct FindSumPairs {
    int *nums1, *nums2, m, n;
};

FindSumPairs *find_sum_pairs_create(const int *nums1, int m, const int *nums2, int n) {
    FindSumPairs *p = xmalloc(sizeof *p);
    *p = (FindSumPairs){copy_ints(nums1, m), copy_ints(nums2, n), m, n};
    return p;
}

void find_sum_pairs_add(FindSumPairs *p, int index, int val) { p->nums2[index] += val; }

int find_sum_pairs_count(const FindSumPairs *p, int total) {
    int pairs = 0;
    for (int i = 0; i < p->m; i++) {
        for (int j = 0; j < p->n; j++) pairs += p->nums1[i] + p->nums2[j] == total;
    }
    return pairs;
}

void find_sum_pairs_free(FindSumPairs *p) {
    free(p->nums1);
    free(p->nums2);
    free(p);
}
