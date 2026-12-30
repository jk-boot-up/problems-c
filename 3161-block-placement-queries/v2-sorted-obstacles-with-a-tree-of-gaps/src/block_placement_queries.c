#include "block_placement_queries.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

/* Stores the gap before the obstacle at x in the segment tree, whose leaves begin at size. */
static void set(int *tree, int size, int x, int gap) {
    int i = x + size;
    for (tree[i] = gap; i > 1; i /= 2) tree[i / 2] = imax(tree[i], tree[i ^ 1]);
}

/* Returns the largest gap before an obstacle from 0 to x. */
static int max_up_to(const int *tree, int size, int x) {
    int best = 0;
    for (int l = size, h = x + size + 1; l < h; l /= 2, h /= 2) {
        if (l % 2 == 1) best = imax(best, tree[l++]);
        if (h % 2 == 1) best = imax(best, tree[--h]);
    }
    return best;
}

/* Returns how many of the sorted numbers are at most x. */
static int count_up_to(const Vec *sorted, int x) {
    int lo = 0, hi = sorted->len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (sorted->data[mid] <= x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

int get_results(int (*queries)[3], int q, bool *out) {
    int max = 0, size = 1, answers = 0;
    for (int i = 0; i < q; i++) max = imax(max, queries[i][1]);
    while (size <= max) size *= 2;
    int *tree = xcalloc(2 * (size_t)size, sizeof *tree);
    Vec obstacles = {0}; /* sorted, with 0 */
    vec_push(&obstacles, 0);
    for (int i = 0; i < q; i++) {
        int x = queries[i][1], at = count_up_to(&obstacles, x), last = obstacles.data[at - 1];
        if (queries[i][0] == 2) {
            out[answers++] = imax(x - last, max_up_to(tree, size, last)) >= queries[i][2];
            continue;
        }
        set(tree, size, x, x - last);
        if (at < obstacles.len) set(tree, size, obstacles.data[at], obstacles.data[at] - x);
        vec_push(&obstacles, x);
        memmove(obstacles.data + at + 1, obstacles.data + at, (size_t)(obstacles.len - 1 - at) * sizeof *obstacles.data);
        obstacles.data[at] = x;
    }
    free(tree);
    vec_free(&obstacles);
    return answers;
}
