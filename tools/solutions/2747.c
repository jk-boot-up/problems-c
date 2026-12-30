//// h
/*
 * Each of the m logs {server, time} is a request to one of the servers 1 to n. Writes for each of the count queries how many
 * servers got no request from time query - x to query to out.
 */
void count_servers(int n, int (*logs)[2], int m, int x, const int *queries, int count, int *out);
//// v1
void count_servers(int n, int (*logs)[2], int m, int x, const int *queries, int count, int *out) {
    bool *active = xmalloc(((size_t)n + 1) * sizeof *active);
    for (int i = 0; i < count; i++) {
        memset(active, 0, ((size_t)n + 1) * sizeof *active);
        out[i] = n;
        for (int j = 0; j < m; j++) {
            int server = logs[j][0], time = logs[j][1];
            if (time < queries[i] - x || time > queries[i] || active[server]) continue;
            active[server] = true;
            out[i]--;
        }
    }
    free(active);
}
//// v2
void count_servers(int n, int (*logs)[2], int m, int x, const int *queries, int count, int *out) {
    int (*by_time)[2] = xmalloc((size_t)m * sizeof *by_time), (*order)[2] = xmalloc((size_t)count * sizeof *order);
    for (int j = 0; j < m; j++) { /* {time, server} */
        by_time[j][0] = logs[j][1];
        by_time[j][1] = logs[j][0];
    }
    for (int i = 0; i < count; i++) { /* {time, index of the query} */
        order[i][0] = queries[i];
        order[i][1] = i;
    }
    qsort(by_time, (size_t)m, sizeof *by_time, cmp_first);
    qsort(order, (size_t)count, sizeof *order, cmp_first);
    int *requests = xcalloc((size_t)n + 1, sizeof *requests), from = 0, to = 0, active = 0; /* per server in the window */
    for (int i = 0; i < count; i++) {
        int time = order[i][0];
        for (; to < m && by_time[to][0] <= time; to++) active += requests[by_time[to][1]]++ == 0;
        for (; from < to && by_time[from][0] < time - x; from++) active -= --requests[by_time[from][1]] == 0;
        out[order[i][1]] = n - active;
    }
    free(by_time);
    free(order);
    free(requests);
}
//// test
TEST(examples) {
    int out[3];
    count_servers(3, ROWS(2, {1, 3}, {2, 6}, {1, 5}), 5, INTS(10, 11), out);
    CHECK_ARR(out, 2, 1, 2);
    count_servers(3, ROWS(2, {2, 4}, {2, 1}, {1, 2}, {3, 1}), 2, INTS(3, 4), out);
    CHECK_ARR(out, 2, 0, 1);
    count_servers(2, ROWS(2, {1, 3}, {2, 9}, {1, 8}), 2, INTS(4, 6, 10), out);
    CHECK_ARR(out, 3, 1, 2, 0);
}
