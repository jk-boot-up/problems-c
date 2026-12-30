//// h
/*
 * Returns in how many orders the numbers from 1 to n (n <= 15) can stand so that at every position i (from 1) the number
 * divides i or i divides the number.
 */
int count_arrangement(int n);
//// v1
/* Returns the ways to put the numbers a[1] to a[position] on the first places. */
static int fill(int *a, int position) {
    if (position < 2) return 1;
    int ways = 0;
    for (int i = 1; i <= position; i++) {
        if (a[i] % position != 0 && position % a[i] != 0) continue;
        swap_int(&a[i], &a[position]);
        ways += fill(a, position - 1);
        swap_int(&a[i], &a[position]);
    }
    return ways;
}

int count_arrangement(int n) {
    int numbers[16];
    for (int i = 0; i <= n; i++) numbers[i] = i;
    return fill(numbers, n);
}
//// v2
int count_arrangement(int n) {
    int size = 1 << n, *ways = xcalloc((size_t)size, sizeof *ways); /* for the set of numbers on the first places */
    ways[0] = 1;
    for (int set = 0; set < size; set++) {
        if (ways[set] == 0) continue;
        int position = __builtin_popcount((unsigned)set) + 1;
        for (int x = 1; x <= n; x++) {
            int bit = 1 << (x - 1);
            if (!(set & bit) && (x % position == 0 || position % x == 0)) ways[set | bit] += ways[set];
        }
    }
    int result = ways[size - 1];
    free(ways);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(2, count_arrangement(2));
    CHECK_INT(1, count_arrangement(1));
    CHECK_INT(3, count_arrangement(3));
    CHECK_INT(8, count_arrangement(4));
    CHECK_INT(24679, count_arrangement(15));
}
