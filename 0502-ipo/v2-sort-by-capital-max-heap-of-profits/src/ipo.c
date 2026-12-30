#include "ipo.h"

#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"

typedef struct {
    int capital;
    int profit;
} Project;

int find_maximized_capital(int k, int w, const int *profits, const int *capital, int n) {
    Project *projects = xmalloc((size_t)n * sizeof *projects);
    for (int i = 0; i < n; i++) projects[i] = (Project){capital[i], profits[i]};
    qsort(projects, (size_t)n, sizeof *projects, cmp_first);
    Heap best = {0}; /* negated profits of the projects we can afford */
    int next = 0;
    for (int round = 0; round < k; round++) {
        while (next < n && projects[next].capital <= w) heap_push(&best, -projects[next++].profit, 0, 0);
        if (best.len == 0) break;
        w -= (int)heap_pop(&best).key;
    }
    heap_free(&best);
    free(projects);
    return w;
}
