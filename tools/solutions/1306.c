//// h
/*
 * From index i, a jump leads to i + arr[i] or i - arr[i] (arr[i] >= 0). Returns whether an index with the value 0 can be
 * reached from start. The array may be changed.
 */
bool can_reach(int *arr, int n, int start);
//// v1
bool can_reach(int *arr, int n, int start) {
    if (start < 0 || start >= n || arr[start] < 0) return false;
    int jump = arr[start];
    if (jump == 0) return true;
    arr[start] = -jump;
    return can_reach(arr, n, start + jump) || can_reach(arr, n, start - jump);
}
//// v2
bool can_reach(int *arr, int n, int start) {
    bool *seen = xcalloc((size_t)n, sizeof *seen), found = false;
    int *queue = xmalloc((size_t)n * sizeof *queue), tail = 0;
    queue[tail++] = start;
    seen[start] = true;
    for (int head = 0; head < tail && !found; head++) {
        int i = queue[head], both[] = {i - arr[i], i + arr[i]};
        found = arr[i] == 0;
        for (int k = 0; k < 2; k++) {
            int next = both[k];
            if (next < 0 || next >= n || seen[next]) continue;
            seen[next] = true;
            queue[tail++] = next;
        }
    }
    free(seen);
    free(queue);
    return found;
}
//// test
TEST(examples) {
    CHECK(can_reach(INTS(4, 2, 3, 0, 3, 1, 2), 5));
    CHECK(can_reach(INTS(4, 2, 3, 0, 3, 1, 2), 0));
    CHECK(!can_reach(INTS(3, 0, 2, 1, 2), 2));
    CHECK(can_reach(INTS(0), 0));
}
