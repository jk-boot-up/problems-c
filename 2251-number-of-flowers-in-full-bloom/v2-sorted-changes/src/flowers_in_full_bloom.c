#include "flowers_in_full_bloom.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

void full_bloom_flowers(int (*flowers)[2], int n, const int *people, int count, int *answer) {
    int (*change)[2] = xmalloc(2 * (size_t)n * sizeof *change), open = 0; /* {day, difference} */
    for (int i = 0; i < n; i++) {
        change[2 * i][0] = flowers[i][0];
        change[2 * i][1] = 1;
        change[2 * i + 1][0] = flowers[i][1] + 1;
        change[2 * i + 1][1] = -1;
    }
    qsort(change, 2 * (size_t)n, sizeof *change, cmp_first);
    for (int i = 0; i < 2 * n; i++) change[i][1] = open += change[i][1]; /* now {day, open flowers} */
    for (int j = 0; j < count; j++) {
        int lo = 0, hi = 2 * n; /* search the first change after the day */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (change[mid][0] <= people[j]) lo = mid + 1; else hi = mid;
        }
        answer[j] = lo > 0 ? change[lo - 1][1] : 0;
    }
    free(change);
}
