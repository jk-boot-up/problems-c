//// h
/*
 * Returns the number of pairs of subsequences that are not empty, have no common index and the same greatest common divisor,
 * modulo 1,000,000,007.
 */
int subsequence_pair_count(const int *nums, int n);
//// v1
static int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }

/* a and b: divisors of both subsequences so far, 0 for an empty one */
static long long count(const int *nums, int n, int a, int b) {
    if (n == 0) return a == b && a > 0;
    return count(nums + 1, n - 1, a, b) + count(nums + 1, n - 1, gcd(a, nums[0]), b)
         + count(nums + 1, n - 1, a, gcd(b, nums[0]));
}

int subsequence_pair_count(const int *nums, int n) { return (int)(count(nums, n, 0, 0) % 1000000007); }
//// v2
#define MOD 1000000007

static int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }

int subsequence_pair_count(const int *nums, int n) {
    int max = 0;
    for (int i = 0; i < n; i++) max = imax(max, nums[i]);
    size_t size = (size_t)max + 1;
    int (*ways)[max + 1] = xcalloc(size, sizeof *ways), (*next)[max + 1] = xmalloc(size * sizeof *next);
    int *g = xmalloc(size * sizeof *g); /* gcd of each number and the current one */
    ways[0][0] = 1;
    for (int i = 0; i < n; i++) {
        for (int a = 0; a <= max; a++) g[a] = gcd(a, nums[i]);
        memcpy(next, ways, size * sizeof *next);
        for (int a = 0; a <= max; a++) {
            for (int b = 0; b <= max; b++) {
                int w = ways[a][b];
                if (w == 0) continue;
                next[g[a]][b] = (next[g[a]][b] + w) % MOD;
                next[a][g[b]] = (next[a][g[b]] + w) % MOD;
            }
        }
        memcpy(ways, next, size * sizeof *ways);
    }
    long long total = 0;
    for (int d = 1; d <= max; d++) total += ways[d][d];
    free(ways);
    free(next);
    free(g);
    return (int)(total % MOD);
}
//// test
TEST(examples) {
    CHECK_INT(10, subsequence_pair_count(INTS(1, 2, 3, 4)));
    CHECK_INT(2, subsequence_pair_count(INTS(10, 20, 30)));
    CHECK_INT(50, subsequence_pair_count(INTS(1, 1, 1, 1)));
    CHECK_INT(0, subsequence_pair_count(INTS(7)));
}
