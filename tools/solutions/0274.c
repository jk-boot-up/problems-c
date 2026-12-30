//// h
/* Returns the largest h such that at least h papers have at least h citations each. */
int h_index(const int *citations, int n);
//// v1
int h_index(const int *citations, int n) {
    int *c = copy_ints(citations, n);
    sort_ints(c, n);
    int h = 0;
    while (h < n && c[n - 1 - h] > h) {
        h++;
    }
    free(c);
    return h;
}
//// v2
int h_index(const int *citations, int n) {
    int *buckets = xcalloc((size_t)n + 1, sizeof *buckets);
    for (int i = 0; i < n; i++) {
        buckets[imin(citations[i], n)]++;
    }
    int h = n, papers = buckets[n];
    while (papers < h) {
        papers += buckets[--h];
    }
    free(buckets);
    return h;
}
//// test
TEST(example1) {
    CHECK_INT(3, h_index(INTS(3, 0, 6, 1, 5)));
}

TEST(example2) {
    CHECK_INT(1, h_index(INTS(1, 3, 1)));
}

TEST(no_citations) {
    CHECK_INT(0, h_index(INTS(0, 0)));
}

TEST(all_highly_cited) {
    CHECK_INT(3, h_index(INTS(100, 100, 100)));
}
