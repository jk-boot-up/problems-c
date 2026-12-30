#include "count_smaller.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

typedef struct {
    const int *nums;
    int *idx; /* the indices, sorted by their numbers */
    int *buf;
    int *count;
} Sorter;

static void sort(Sorter *s, int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2, i = lo, j = mid + 1, k = lo;
    sort(s, lo, mid);
    sort(s, mid + 1, hi);
    while (i <= mid || j <= hi) {
        if (j > hi || (i <= mid && s->nums[s->idx[i]] <= s->nums[s->idx[j]])) {
            s->count[s->idx[i]] += j - (mid + 1); /* these numbers of the right half are smaller */
            s->buf[k++] = s->idx[i++];
        } else {
            s->buf[k++] = s->idx[j++];
        }
    }
    memcpy(s->idx + lo, s->buf + lo, (size_t)(hi - lo + 1) * sizeof *s->idx);
}

void count_smaller(const int *nums, int n, int *out) {
    size_t size = (size_t)n * sizeof(int);
    Sorter s = {nums, xmalloc(size), xmalloc(size), out};
    for (int i = 0; i < n; i++) {
        s.idx[i] = i;
        out[i] = 0;
    }
    sort(&s, 0, n - 1);
    free(s.idx);
    free(s.buf);
}
