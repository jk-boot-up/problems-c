//// h
/* Returns the longest string that all n strings start with. The caller frees it. */
char *longest_common_prefix(char *const *strs, int n);
//// v1
char *longest_common_prefix(char *const *strs, int n) {
    char **sorted = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, strs, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_str);
    const char *first = sorted[0], *last = sorted[n - 1];
    int length = 0;
    while (first[length] && first[length] == last[length]) length++;
    free(sorted);
    return copy_mem(first, length);
}
//// v2
char *longest_common_prefix(char *const *strs, int n) {
    const char *first = strs[0];
    for (int c = 0; first[c]; c++) {
        for (int i = 1; i < n; i++) {
            if (strs[i][c] != first[c]) { /* also true at the end of strs[i] */
                return copy_mem(first, c);
            }
        }
    }
    return copy_str(first);
}
//// sub
equal to `strs[0].charAt(c)`. => equal to `strs[0][c]`.
the prefix is `strs[0].substring(0, c)`. => the prefix consists of the first `c` characters of `strs[0]`.
//// test
TEST(shared_prefix) {
    CHECK_STR_FREE("fl", longest_common_prefix(STRS("flower", "flow", "flight")));
}

TEST(no_prefix) {
    CHECK_STR_FREE("", longest_common_prefix(STRS("dog", "racecar", "car")));
}

TEST(single_string) {
    CHECK_STR_FREE("alone", longest_common_prefix(STRS("alone")));
}

TEST(one_is_prefix_of_other) {
    CHECK_STR_FREE("ab", longest_common_prefix(STRS("abc", "ab")));
}
