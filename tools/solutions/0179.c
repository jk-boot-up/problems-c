//// h
/* Joins the n numbers >= 0 in the order that gives the largest number. The caller frees the text. */
char *largest_number(const int *nums, int n);
//// v1
/* Returns whether the text of a followed by b is larger than b followed by a. */
static bool better(int a, int b) {
    char ab[24], ba[24];
    snprintf(ab, sizeof ab, "%d%d", a, b);
    snprintf(ba, sizeof ba, "%d%d", b, a);
    return strcmp(ab, ba) > 0;
}

char *largest_number(const int *nums, int n) {
    int *rest = copy_ints(nums, n);
    StrBuf out = {0};
    for (int i = 0; i < n; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) {
            if (better(rest[j], rest[best])) best = j;
        }
        swap_int(&rest[i], &rest[best]);
        sb_int(&out, rest[i]);
    }
    free(rest);
    if (out.data[0] == '0') out.len = 1; /* all numbers are 0 */
    return sb_take(&out);
}
//// v2
/* a comes first if the text of a followed by b is larger than b followed by a. */
static int by_concatenation(const void *a, const void *b) {
    char ab[24], ba[24];
    snprintf(ab, sizeof ab, "%d%d", *(const int *)a, *(const int *)b);
    snprintf(ba, sizeof ba, "%d%d", *(const int *)b, *(const int *)a);
    return strcmp(ba, ab);
}

char *largest_number(const int *nums, int n) {
    int *sorted = copy_ints(nums, n);
    StrBuf out = {0};
    qsort(sorted, (size_t)n, sizeof *sorted, by_concatenation);
    for (int i = 0; i < n; i++) sb_int(&out, sorted[i]);
    if (sorted[0] == 0) out.len = 1; /* all numbers are 0 */
    free(sorted);
    return sb_take(&out);
}
//// sub
The order rule is the same as with a library sort, only the sorting is slower. => The order rule is the same as with `qsort`, only the sorting is slower.
**O(n · L)** — the numbers as texts. => **O(n · L)** — copies of the numbers and the result; the texts for a comparison need only constant space.
**O(n · L)** — the strings. => **O(n · L)** — copies of the numbers and the result.
//// test
TEST(examples) {
    CHECK_STR_FREE("210", largest_number(INTS(10, 2)));
    CHECK_STR_FREE("9534330", largest_number(INTS(3, 30, 34, 5, 9)));
    CHECK_STR_FREE("0", largest_number(INTS(0, 0)));
    CHECK_STR_FREE("1", largest_number(INTS(1)));
    CHECK_STR_FREE("43243432", largest_number(INTS(432, 43243)));
}
