//// h
/* Starting with capital w, returns the most capital after at most k projects; project i needs capital[i], earns profits[i]. */
int find_maximized_capital(int k, int w, const int *profits, const int *capital, int n);
//// v1
int find_maximized_capital(int k, int w, const int *profits, const int *capital, int n) {
    bool *done = xcalloc((size_t)n, sizeof *done);
    for (int round = 0; round < k; round++) {
        int best = -1;
        for (int i = 0; i < n; i++) {
            if (!done[i] && capital[i] <= w && (best < 0 || profits[i] > profits[best])) best = i;
        }
        if (best < 0) break;
        done[best] = true;
        w += profits[best];
    }
    free(done);
    return w;
}
//// v2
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
//// test
TEST(example1) {
    CHECK_INT(4, find_maximized_capital(2, 0, (int[]){1, 2, 3}, (int[]){0, 1, 1}, 3));
}

TEST(example2) {
    CHECK_INT(6, find_maximized_capital(3, 0, (int[]){1, 2, 3}, (int[]){0, 1, 2}, 3));
}

TEST(cannot_start) {
    CHECK_INT(0, find_maximized_capital(1, 0, (int[]){1, 2, 3}, (int[]){1, 1, 2}, 3));
}
