//// h
/* An edge goes from each of the n nodes to edges[i], or nowhere if it is -1. Returns the length of the longest cycle, or -1. */
int longest_cycle(const int *edges, int n);
//// v1
int longest_cycle(const int *edges, int n) {
    int *in = xcalloc((size_t)n, sizeof *in), best = -1; /* edges into each node; -1 = removed or counted */
    for (int i = 0; i < n; i++) {
        if (edges[i] >= 0) in[edges[i]]++;
    }
    for (int i = 0; i < n; i++) {
        for (int at = i; at >= 0 && in[at] == 0; at = edges[at]) {
            in[at] = -1;
            if (edges[at] >= 0) in[edges[at]]--;
        }
    }
    for (int i = 0; i < n; i++) {
        int length = 0;
        for (int at = i; in[at] > 0; at = edges[at]) {
            in[at] = -1;
            length++;
        }
        if (length > 0) best = imax(best, length);
    }
    free(in);
    return best;
}
//// v2
int longest_cycle(const int *edges, int n) {
    int *time = xcalloc((size_t)n, sizeof *time), clock = 1, best = -1; /* time of the visit; 0 = not visited */
    for (int i = 0; i < n; i++) {
        int start = clock, at = i;
        while (at != -1 && time[at] == 0) {
            time[at] = clock++;
            at = edges[at];
        }
        if (at != -1 && time[at] >= start) best = imax(best, clock - time[at]); /* met this walk again */
    }
    free(time);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(3, longest_cycle(INTS(3, 3, 4, 2, 3)));
    CHECK_INT(-1, longest_cycle(INTS(2, -1, 3, 1)));
    CHECK_INT(4, longest_cycle(INTS(1, 0, 3, 4, 5, 2)));
}
