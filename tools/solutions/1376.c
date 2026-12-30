//// h
/*
 * manager[i] is the manager of employee i, or -1 for the head. Employee i needs inform_time[i] minutes to inform all direct
 * subordinates. Returns the minutes until all n employees know a message of the head.
 */
int num_of_minutes(int n, int head_id, const int *manager, const int *inform_time);
//// v1
int num_of_minutes(int n, int head_id, const int *manager, const int *inform_time) {
    size_t size = (size_t)n * sizeof(int);
    int *first_child = xmalloc(size), *next_sibling = xmalloc(size), *time = xmalloc(size), *queue = xmalloc(size);
    for (int i = 0; i < n; i++) first_child[i] = -1;
    for (int i = 0; i < n; i++) {
        if (manager[i] == -1) continue;
        next_sibling[i] = first_child[manager[i]];
        first_child[manager[i]] = i;
    }
    int head = 0, tail = 0, best = 0;
    time[head_id] = 0;
    queue[tail++] = head_id;
    while (head < tail) {
        int p = queue[head++];
        best = imax(best, time[p]);
        for (int c = first_child[p]; c != -1; c = next_sibling[c]) {
            time[c] = time[p] + inform_time[p];
            queue[tail++] = c;
        }
    }
    free(first_child);
    free(next_sibling);
    free(time);
    free(queue);
    return best;
}
//// v2
int num_of_minutes(int n, int head_id, const int *manager, const int *inform_time) {
    int *boss = copy_ints(manager, n), *total = copy_ints(inform_time, n), latest = 0;
    boss[head_id] = -1;
    for (int i = 0; i < n; i++) {
        int time = 0;
        for (int p = i; boss[p] >= 0; p = boss[p]) time += total[boss[p]];
        latest = imax(latest, time);
        for (int p = i; boss[p] >= 0;) { /* later ways can end at these employees */
            int above = boss[p], time_above = time - total[above];
            total[p] += time;
            boss[p] = -1;
            time = time_above;
            p = above;
        }
    }
    free(boss);
    free(total);
    return latest;
}
//// test
TEST(examples) {
    CHECK_INT(0, num_of_minutes(1, 0, (int[]){-1}, (int[]){0}));
    CHECK_INT(1, num_of_minutes(6, 2, (int[]){2, 2, -1, 2, 2, 2}, (int[]){0, 0, 1, 0, 0, 0}));
    CHECK_INT(21, num_of_minutes(7, 6, (int[]){1, 2, 3, 4, 5, 6, -1}, (int[]){0, 6, 5, 4, 3, 2, 1}));
    CHECK_INT(3, num_of_minutes(4, 0, (int[]){-1, 0, 0, 1}, (int[]){1, 2, 5, 0}));
}

TEST(long_chain) {
    enum { N = 100000 };
    static int manager[N], inform[N];
    for (int i = 0; i < N; i++) {
        manager[i] = i - 1;
        inform[i] = 1;
    }
    CHECK_INT(N - 1, num_of_minutes(N, 0, manager, inform));
}
