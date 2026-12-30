//// h
/*
 * The letters at the two indices of each pair may be swapped any number of times. Returns the smallest text that can be
 * reached; the caller frees it.
 */
char *smallest_string_with_swaps(const char *s, int (*pairs)[2], int count);
//// v1
char *smallest_string_with_swaps(const char *s, int (*pairs)[2], int count) {
    int n = (int)strlen(s);
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < count; i++) {
        vec_push(&graph[pairs[i][0]], pairs[i][1]);
        vec_push(&graph[pairs[i][1]], pairs[i][0]);
    }
    char *out = copy_str(s), *letters = xmalloc((size_t)n + 1);
    bool *seen = xcalloc((size_t)n, sizeof *seen);
    int *group = xmalloc((size_t)n * sizeof *group);
    for (int i = 0; i < n; i++) {
        if (seen[i]) continue;
        int size = 0;
        group[size++] = i;
        seen[i] = true;
        for (int k = 0; k < size; k++) {
            const Vec *next = &graph[group[k]];
            for (int e = 0; e < next->len; e++) {
                if (seen[next->data[e]]) continue;
                seen[next->data[e]] = true;
                group[size++] = next->data[e];
            }
        }
        for (int k = 0; k < size; k++) letters[k] = s[group[k]];
        sort_ints(group, size);
        qsort(letters, (size_t)size, 1, cmp_char);
        for (int k = 0; k < size; k++) out[group[k]] = letters[k];
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(letters);
    free(seen);
    free(group);
    return out;
}
//// v2
static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

char *smallest_string_with_swaps(const char *s, int (*pairs)[2], int count) {
    int n = (int)strlen(s), *parent = xmalloc((size_t)n * sizeof *parent);
    for (int i = 0; i < n; i++) parent[i] = i;
    for (int i = 0; i < count; i++) parent[find(parent, pairs[i][0])] = find(parent, pairs[i][1]);
    Heap *letters = xcalloc((size_t)n, sizeof *letters); /* one per group */
    char *out = copy_str(s);
    for (int i = 0; i < n; i++) heap_push(&letters[find(parent, i)], s[i], 0, 0);
    for (int i = 0; i < n; i++) out[i] = (char)heap_pop(&letters[find(parent, i)]).key;
    for (int i = 0; i < n; i++) heap_free(&letters[i]);
    free(letters);
    free(parent);
    return out;
}
//// test
TEST(examples) {
    CHECK_STR_FREE("bacd", smallest_string_with_swaps("dcab", ROWS(2, {0, 3}, {1, 2})));
    CHECK_STR_FREE("abcd", smallest_string_with_swaps("dcab", ROWS(2, {0, 3}, {1, 2}, {0, 2})));
    CHECK_STR_FREE("abc", smallest_string_with_swaps("cba", ROWS(2, {0, 1}, {1, 2})));
    CHECK_STR_FREE("zyx", smallest_string_with_swaps("zyx", NULL, 0));
}
