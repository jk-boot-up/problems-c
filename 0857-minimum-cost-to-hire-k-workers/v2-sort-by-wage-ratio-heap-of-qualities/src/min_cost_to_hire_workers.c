#include "min_cost_to_hire_workers.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>

#include "alloc.h"
#include "heap.h"

typedef struct {
    double ratio; /* wage per quality */
    int quality;
} Worker;

static int by_ratio(const void *a, const void *b) {
    double x = ((const Worker *)a)->ratio, y = ((const Worker *)b)->ratio;
    return (x > y) - (x < y);
}

double mincost_to_hire_workers(const int *quality, const int *wage, int n, int k) {
    Worker *workers = xmalloc((size_t)n * sizeof *workers);
    for (int i = 0; i < n; i++) workers[i] = (Worker){(double)wage[i] / quality[i], quality[i]};
    qsort(workers, (size_t)n, sizeof *workers, by_ratio);
    Heap hired = {0}; /* the largest quality on top */
    double best = DBL_MAX;
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        heap_push(&hired, -workers[i].quality, 0, 0);
        sum += workers[i].quality;
        if (hired.len > k) sum += heap_pop(&hired).key;
        if (hired.len == k) best = fmin(best, (double)sum * workers[i].ratio);
    }
    free(workers);
    heap_free(&hired);
    return best;
}
