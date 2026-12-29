//// h
/* Returns whether the four cards (1 to 9) give 24 with +, -, *, / and parentheses, each card used once. */
bool judge_point24(const int cards[4]);
//// v1
/* The fraction p / q in lowest terms, as one number. */
static long long pack(long long p, long long q) {
    long long a = p, b = q;
    while (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return p / a * (1 << 20) + q / a;
}

/* Adds all results of x and y to the set. */
static void combine(long long x, long long y, HashMap *out) {
    long long p = x >> 20, q = x & 0xfffff, r = y >> 20, s = y & 0xfffff;
    map_add(out, pack(p * s + r * q, q * s));
    map_add(out, pack(llabs(p * s - r * q), q * s));
    map_add(out, pack(p * r, q * s));
    if (r != 0) map_add(out, pack(p * s, q * r));
}

bool judge_point24(const int cards[4]) {
    HashMap values[16] = {{0}}; /* all results for each set of cards */
    for (int i = 0; i < 4; i++) map_add(&values[1 << i], pack(cards[i], 1));
    for (int set = 1; set < 16; set++) {
        for (int a = (set - 1) & set; a > 0; a = (a - 1) & set) {
            for (MapEntry *x = NULL; (x = map_next(&values[a], x));) {
                for (MapEntry *y = NULL; (y = map_next(&values[set ^ a], y));) combine(x->key, y->key, &values[set]);
            }
        }
    }
    bool possible = map_has(&values[15], pack(24, 1));
    for (int set = 0; set < 16; set++) map_free(&values[set]);
    return possible;
}
//// v2
static bool solve(const double *a, int n) {
    if (n == 1) return fabs(a[0] - 24) < 1e-6;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double x = a[i], y = a[j], results[6] = {x + y, x - y, y - x, x * y}, next[3];
            int count = 4, size = 0;
            if (y != 0) results[count++] = x / y;
            if (x != 0) results[count++] = y / x;
            for (int k = 0; k < n; k++) {
                if (k != i && k != j) next[size++] = a[k];
            }
            for (int k = 0; k < count; k++) {
                next[size] = results[k];
                if (solve(next, size + 1)) return true;
            }
        }
    }
    return false;
}

bool judge_point24(const int cards[4]) {
    return solve((double[]){cards[0], cards[1], cards[2], cards[3]}, 4);
}
//// test
TEST(examples) {
    CHECK(judge_point24((int[]){4, 1, 8, 7}));
    CHECK(!judge_point24((int[]){1, 2, 1, 2}));
    CHECK(judge_point24((int[]){3, 3, 8, 8}));
    CHECK(judge_point24((int[]){1, 3, 4, 6}));
    CHECK(!judge_point24((int[]){1, 1, 1, 1}));
}
