//// h
/* Returns the largest XOR of two of the numbers (>= 0). */
int find_maximum_xor(const int *nums, int n);
//// v1
int find_maximum_xor(const int *nums, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) best = imax(best, nums[i] ^ nums[j]);
    }
    return best;
}
//// v2
int find_maximum_xor(const int *nums, int n) {
    int best = 0;
    for (int b = 30; b >= 0; b--) {
        int candidate = best >> b | 1; /* best has zeros from bit b on */
        HashMap prefixes = {0};
        for (int i = 0; i < n; i++) {
            map_add(&prefixes, nums[i] >> b);
            if (!map_has(&prefixes, nums[i] >> b ^ candidate)) continue;
            best |= 1 << b;
            break;
        }
        map_free(&prefixes);
    }
    return best;
}
//// v3
int find_maximum_xor(const int *nums, int n) {
    int (*child)[2] = xcalloc(31 * (size_t)n + 1, sizeof *child), size = 1, best = 0; /* node 0 is the root, 0 no child */
    for (int i = 0; i < n; i++) {
        int node = 0, partner = 0, xor = 0;
        for (int b = 30; b >= 0; b--) {
            int bit = nums[i] >> b & 1;
            if (child[node][bit] == 0) child[node][bit] = size++;
            node = child[node][bit];
        }
        for (int b = 30; b >= 0; b--) {
            int wanted = 1 - (nums[i] >> b & 1);
            bool found = child[partner][wanted] != 0;
            if (found) xor |= 1 << b;
            partner = child[partner][found ? wanted : 1 - wanted];
        }
        best = imax(best, xor);
    }
    free(child);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(28, find_maximum_xor(INTS(3, 10, 5, 25, 2, 8)));
    CHECK_INT(127, find_maximum_xor(INTS(14, 70, 53, 83, 49, 91, 36, 80, 92, 51, 66, 70)));
    CHECK_INT(0, find_maximum_xor(INTS(7)));
    CHECK_INT(2147483647, find_maximum_xor(INTS(0, 2147483647)));
}
