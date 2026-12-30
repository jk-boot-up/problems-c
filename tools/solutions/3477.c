//// h
/*
 * Each fruit goes to the leftmost free basket that is large enough; a basket takes one kind. Both arrays have n numbers.
 * Returns the number of fruits without a basket.
 */
int num_of_unplaced_fruits(const int *fruits, const int *baskets, int n);
//// v1
int num_of_unplaced_fruits(const int *fruits, const int *baskets, int n) {
    bool *used = xcalloc((size_t)n, sizeof *used);
    int unplaced = 0;
    for (int f = 0; f < n; f++) {
        int b = 0;
        while (b < n && (used[b] || baskets[b] < fruits[f])) b++;
        if (b == n) unplaced++; else used[b] = true;
    }
    free(used);
    return unplaced;
}
//// v2
int num_of_unplaced_fruits(const int *fruits, const int *baskets, int n) {
    int size = 1, unplaced = 0;
    while (size < n) size *= 2;
    int *max = xcalloc(2 * (size_t)size, sizeof *max); /* segment tree: the root is 1, the leaves begin at size */
    memcpy(max + size, baskets, (size_t)n * sizeof *max);
    for (int i = size - 1; i > 0; i--) max[i] = imax(max[2 * i], max[2 * i + 1]);
    for (int f = 0; f < n; f++) {
        if (max[1] < fruits[f]) {
            unplaced++;
            continue;
        }
        int node = 1;
        while (node < size) node = max[2 * node] >= fruits[f] ? 2 * node : 2 * node + 1;
        max[node] = 0;
        while ((node /= 2) > 0) max[node] = imax(max[2 * node], max[2 * node + 1]);
    }
    free(max);
    return unplaced;
}
//// test
TEST(examples) {
    CHECK_INT(1, num_of_unplaced_fruits((int[]){4, 2, 5}, INTS(3, 5, 4)));
    CHECK_INT(0, num_of_unplaced_fruits((int[]){3, 6, 1}, INTS(6, 4, 7)));
    CHECK_INT(1, num_of_unplaced_fruits((int[]){9}, INTS(8)));
}
