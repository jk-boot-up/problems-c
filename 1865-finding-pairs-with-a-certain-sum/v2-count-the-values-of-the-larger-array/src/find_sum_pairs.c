#include "find_sum_pairs.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

struct FindSumPairs {
    int *nums1, *nums2, m;
    HashMap count; /* how often each value occurs in nums2 */
};

FindSumPairs *find_sum_pairs_create(const int *nums1, int m, const int *nums2, int n) {
    FindSumPairs *p = xcalloc(1, sizeof *p);
    p->nums1 = copy_ints(nums1, m);
    p->nums2 = copy_ints(nums2, n);
    p->m = m;
    for (int i = 0; i < n; i++) ++*map_at(&p->count, nums2[i]);
    return p;
}

void find_sum_pairs_add(FindSumPairs *p, int index, int val) {
    --*map_at(&p->count, p->nums2[index]);
    p->nums2[index] += val;
    ++*map_at(&p->count, p->nums2[index]);
}

int find_sum_pairs_count(const FindSumPairs *p, int total) {
    int pairs = 0;
    for (int i = 0; i < p->m; i++) pairs += (int)map_get(&p->count, total - p->nums1[i], 0);
    return pairs;
}

void find_sum_pairs_free(FindSumPairs *p) {
    free(p->nums1);
    free(p->nums2);
    map_free(&p->count);
    free(p);
}
