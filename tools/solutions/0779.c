//// h
/* Row 1 is 0; each next row replaces 0 by 01 and 1 by 10. Returns the k-th symbol of row n (both from 1 on). */
int kth_grammar(int n, int k);
//// v1
int kth_grammar(int n, int k) {
    if (n == 1) return 0;
    int parent = kth_grammar(n - 1, (k + 1) / 2);
    return k % 2 == 1 ? parent : 1 - parent;
}
//// v2
int kth_grammar(int n, int k) {
    (void)n; /* the beginning is the same in all rows */
    int symbol = 0;
    for (int x = k - 1; x != 0; x &= x - 1) symbol = 1 - symbol; /* removes the lowest 1 */
    return symbol;
}
//// test
TEST(symbol) {
    CHECK_INT(0, kth_grammar(1, 1));
    CHECK_INT(0, kth_grammar(2, 1));
    CHECK_INT(1, kth_grammar(2, 2));
    CHECK_INT(1, kth_grammar(3, 3));
    CHECK_INT(0, kth_grammar(3, 4));
    CHECK_INT(1, kth_grammar(4, 5));
    CHECK_INT(0, kth_grammar(30, 434991989));
}

TEST(matches_built_rows) {
    int row[512] = {0};
    for (int n = 1, length = 1; n <= 10; n++, length *= 2) {
        for (int k = 1; k <= length; k++) CHECK_INT(row[k - 1], kth_grammar(n, k));
        for (int i = length - 1; i >= 0 && length < 512; i--) {
            row[2 * i + 1] = 1 - row[i];
            row[2 * i] = row[i];
        }
    }
}
