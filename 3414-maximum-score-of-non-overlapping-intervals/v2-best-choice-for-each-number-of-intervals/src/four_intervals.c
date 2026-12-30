#include "four_intervals.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

typedef struct {
    long long weight;
    int picks[4], size; /* sorted */
} Choice;

static Choice added(Choice c, int index, int weight) {
    int at = c.size++;
    for (; at > 0 && c.picks[at - 1] > index; at--) c.picks[at] = c.picks[at - 1];
    c.picks[at] = index;
    c.weight += weight;
    return c;
}

static bool beats(const Choice *a, const Choice *b) {
    if (a->weight != b->weight) return a->weight > b->weight;
    for (int i = 0; i < a->size && i < b->size; i++) {
        if (a->picks[i] != b->picks[i]) return a->picks[i] < b->picks[i];
    }
    return a->size < b->size;
}

Vec maximum_weight(int (*intervals)[3], int n) {
    int (*order)[2] = xmalloc((size_t)n * sizeof *order); /* {right end, index} */
    for (int i = 0; i < n; i++) {
        order[i][0] = intervals[i][1];
        order[i][1] = i;
    }
    qsort(order, (size_t)n, sizeof *order, cmp_first);
    Choice (*best)[5] = xcalloc((size_t)n + 1, sizeof *best); /* best[i][c]: up to c of the first i intervals */
    for (int i = 0; i < n; i++) {
        const int *interval = intervals[order[i][1]];
        int lo = 0, hi = i; /* number of intervals that end before this one starts */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (order[mid][0] < interval[0]) lo = mid + 1; else hi = mid;
        }
        for (int c = 1; c <= 4; c++) {
            Choice take = added(best[lo][c - 1], order[i][1], interval[2]);
            best[i + 1][c] = beats(&take, &best[i][c]) ? take : best[i][c];
        }
    }
    Vec result = vec_copy(best[n][4].picks, best[n][4].size);
    free(order);
    free(best);
    return result;
}
