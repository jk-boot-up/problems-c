//// h
/*
 * Writes the names to out, from the tallest person to the smallest; the n heights are different. The strings still belong
 * to names.
 */
void sort_people(char *const *names, const int *heights, int n, const char **out);
//// v1
void sort_people(char *const *names, const int *heights, int n, const char **out) {
    for (int i = 0; i < n; i++) {
        int taller = 0;
        for (int j = 0; j < n; j++) taller += heights[j] > heights[i];
        out[taller] = names[i];
    }
}
//// v2
void sort_people(char *const *names, const int *heights, int n, const char **out) {
    int (*order)[2] = xmalloc((size_t)n * sizeof *order); /* {-height, index} */
    for (int i = 0; i < n; i++) {
        order[i][0] = -heights[i];
        order[i][1] = i;
    }
    qsort(order, (size_t)n, sizeof *order, cmp_first);
    for (int i = 0; i < n; i++) out[i] = names[order[i][1]];
    free(order);
}
//// sub
Sorting indices avoids pairs and leaves the input unchanged. => Each index is sorted together with its height, which leaves the input unchanged.
**O(n)** — the indices. => **O(n)** — the pairs of height and index.
//// test
TEST(examples) {
    const char *out[3];
    sort_people((char *[]){"Mary", "John", "Emma"}, INTS(180, 165, 170), out);
    CHECK_STR("Mary", out[0]);
    CHECK_STR("Emma", out[1]);
    CHECK_STR("John", out[2]);
    sort_people((char *[]){"Alice", "Bob", "Bob"}, INTS(155, 185, 150), out);
    CHECK_STR("Bob", out[0]);
    CHECK_STR("Alice", out[1]);
    CHECK_STR("Bob", out[2]);
}
