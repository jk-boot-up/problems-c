//// h
/*
 * Hires k of the n workers. All are paid in the same ratio to their quality, and each gets at least the own wage. Returns
 * the lowest total cost.
 */
double mincost_to_hire_workers(const int *quality, const int *wage, int n, int k);
//// v1
double mincost_to_hire_workers(const int *quality, const int *wage, int n, int k) {
    int *available = xmalloc((size_t)n * sizeof *available);
    double best = DBL_MAX;
    for (int i = 0; i < n; i++) { /* worker i gets exactly the own wage */
        int size = 0, sum = 0;
        for (int j = 0; j < n; j++) {
            if ((long long)wage[j] * quality[i] <= (long long)wage[i] * quality[j]) available[size++] = quality[j];
        }
        if (size < k) continue;
        sort_ints(available, size);
        for (int j = 0; j < k; j++) sum += available[j];
        best = fmin(best, (double)sum * wage[i] / quality[i]);
    }
    free(available);
    return best;
}
//// v2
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
//// test
TEST(examples) {
    CHECK_NEAR(105.0, mincost_to_hire_workers((int[]){10, 20, 5}, (int[]){70, 50, 30}, 3, 2));
    CHECK_NEAR(30.66667, mincost_to_hire_workers((int[]){3, 1, 10, 10, 1}, (int[]){4, 8, 2, 2, 7}, 5, 3));
    CHECK_NEAR(7.0, mincost_to_hire_workers((int[]){4}, (int[]){7}, 1, 1));
}
