//// h
/* Child i needs a cookie of at least size g[i]; s holds the sizes. Returns how many children can get one. */
int find_content_children(const int *g, int children, const int *s, int cookies);
//// v1
int find_content_children(const int *g, int children, const int *s, int cookies) {
    bool *used = xcalloc((size_t)cookies + 1, sizeof *used);
    int content = 0;
    for (int i = 0; i < children; i++) {
        int best = -1;
        for (int j = 0; j < cookies; j++) {
            if (!used[j] && s[j] >= g[i] && (best < 0 || s[j] < s[best])) best = j;
        }
        if (best < 0) continue;
        used[best] = true;
        content++;
    }
    free(used);
    return content;
}
//// v2
int find_content_children(const int *g, int children, const int *s, int cookies) {
    int *greed = copy_ints(g, children), *size = copy_ints(s, cookies), child = 0;
    sort_ints(greed, children);
    sort_ints(size, cookies);
    for (int j = 0; j < cookies && child < children; j++) {
        if (size[j] >= greed[child]) child++;
    }
    free(greed);
    free(size);
    return child;
}
//// test
TEST(examples) {
    CHECK_INT(1, find_content_children(INTS(1, 2, 3), INTS(1, 1)));
    CHECK_INT(2, find_content_children(INTS(1, 2), INTS(1, 2, 3)));
    CHECK_INT(0, find_content_children(INTS(1), (int[]){0}, 0));
    CHECK_INT(2, find_content_children(INTS(10, 9, 8, 7), INTS(5, 6, 7, 8)));
}
