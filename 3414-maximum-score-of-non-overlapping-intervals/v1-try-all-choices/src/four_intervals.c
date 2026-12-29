#include "four_intervals.h"

#include <stdbool.h>

#include "vec.h"

typedef struct {
    long long weight;
    int picks[4], size;
} Choice;

/* Tries to add further intervals from this index on. */
static void choose(int (*intervals)[3], int n, int from, Choice *now, Choice *best) {
    if (now->weight > best->weight) *best = *now;
    if (now->size == 4) return;
    for (int i = from; i < n; i++) {
        bool possible = true;
        for (int k = 0; k < now->size; k++) {
            const int *p = intervals[now->picks[k]];
            possible &= p[1] < intervals[i][0] || intervals[i][1] < p[0];
        }
        if (!possible) continue;
        now->picks[now->size++] = i;
        now->weight += intervals[i][2];
        choose(intervals, n, i + 1, now, best);
        now->weight -= intervals[i][2];
        now->size--;
    }
}

Vec maximum_weight(int (*intervals)[3], int n) {
    Choice now = {0}, best = {0};
    choose(intervals, n, 0, &now, &best);
    return vec_copy(best.picks, best.size);
}
