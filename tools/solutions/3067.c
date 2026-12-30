//// h
/*
 * The m edges {a, b, weight} form a tree of m + 1 servers. Writes for each server c to out how many pairs a < b of other
 * servers have distances to c that are divisible by signal_speed, with ways that share no edge.
 */
void count_pairs_of_connectable_servers(int (*edges)[3], int m, int signal_speed, int *out);
//// v1
/* Writes the distances of all servers behind this one to row; at holds the indices of the edges at each server. */
static void measure(const Vec *at, int (*edges)[3], int node, int parent, int distance, int *row) {
    row[node] = distance;
    for (int i = 0; i < at[node].len; i++) {
        const int *e = edges[at[node].data[i]];
        int next = e[0] == node ? e[1] : e[0];
        if (next != parent) measure(at, edges, next, node, distance + e[2], row);
    }
}

void count_pairs_of_connectable_servers(int (*edges)[3], int m, int signal_speed, int *out) {
    int n = m + 1;
    Vec *at = xcalloc((size_t)n, sizeof *at);
    for (int i = 0; i < m; i++) {
        vec_push(&at[edges[i][0]], i);
        vec_push(&at[edges[i][1]], i);
    }
    int (*d)[n] = xmalloc((size_t)n * sizeof *d);
    for (int i = 0; i < n; i++) measure(at, edges, i, -1, 0, d[i]);
    for (int c = 0; c < n; c++) {
        out[c] = 0;
        for (int a = 0; a < n; a++) {
            if (a == c || d[a][c] % signal_speed != 0) continue;
            for (int b = a + 1; b < n; b++) {
                out[c] += b != c && d[c][b] % signal_speed == 0 && d[a][c] + d[c][b] == d[a][b];
            }
        }
    }
    for (int i = 0; i < n; i++) vec_free(&at[i]);
    free(at);
    free(d);
}
//// v2
/* Returns the number of fitting servers from this one on; at holds the indices of the edges at each server. */
static int fitting(const Vec *at, int (*edges)[3], int speed, int node, int parent, int distance) {
    int found = distance % speed == 0;
    for (int i = 0; i < at[node].len; i++) {
        const int *e = edges[at[node].data[i]];
        int next = e[0] == node ? e[1] : e[0];
        if (next != parent) found += fitting(at, edges, speed, next, node, distance + e[2]);
    }
    return found;
}

void count_pairs_of_connectable_servers(int (*edges)[3], int m, int signal_speed, int *out) {
    int n = m + 1;
    Vec *at = xcalloc((size_t)n, sizeof *at);
    for (int i = 0; i < m; i++) {
        vec_push(&at[edges[i][0]], i);
        vec_push(&at[edges[i][1]], i);
    }
    for (int c = 0; c < n; c++) {
        int before = 0;
        out[c] = 0;
        for (int i = 0; i < at[c].len; i++) {
            const int *e = edges[at[c].data[i]];
            int branch = fitting(at, edges, signal_speed, e[0] == c ? e[1] : e[0], c, e[2]);
            out[c] += before * branch;
            before += branch;
        }
    }
    for (int i = 0; i < n; i++) vec_free(&at[i]);
    free(at);
}
//// test
TEST(examples) {
    int out[7];
    count_pairs_of_connectable_servers(ROWS(3, {0, 1, 1}, {1, 2, 5}, {2, 3, 13}, {3, 4, 9}, {4, 5, 2}), 1, out);
    CHECK_ARR(out, 6, 0, 4, 6, 6, 4, 0);
    count_pairs_of_connectable_servers(ROWS(3, {0, 6, 3}, {6, 5, 3}, {0, 3, 1}, {3, 2, 7}, {3, 1, 6}, {3, 4, 2}), 3, out);
    CHECK_ARR(out, 7, 2, 0, 0, 0, 0, 0, 2);
    count_pairs_of_connectable_servers(ROWS(3, {0, 1, 4}), 2, out);
    CHECK_ARR(out, 2, 0, 0);
}
