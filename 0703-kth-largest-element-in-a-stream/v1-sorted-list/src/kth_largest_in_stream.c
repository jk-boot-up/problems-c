#include "kth_largest_in_stream.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

struct KthLargest {
    int k;
    Vec sorted;
};

KthLargest *kth_largest_create(int k, const int *nums, int n) {
    KthLargest *s = xmalloc(sizeof *s);
    *s = (KthLargest){k, vec_copy(nums, n)};
    sort_ints(s->sorted.data, n);
    return s;
}

int kth_largest_add(KthLargest *s, int val) {
    int lo = 0, hi = s->sorted.len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (s->sorted.data[mid] < val) lo = mid + 1; else hi = mid;
    }
    vec_push(&s->sorted, val); /* makes room; now shift the larger values */
    int *data = s->sorted.data, len = s->sorted.len;
    memmove(data + lo + 1, data + lo, (size_t)(len - 1 - lo) * sizeof *data);
    data[lo] = val;
    return data[len - s->k];
}

void kth_largest_free(KthLargest *s) {
    vec_free(&s->sorted);
    free(s);
}
