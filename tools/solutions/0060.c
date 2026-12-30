//// h
/* Returns the k-th permutation (from 1 on, in sorted order) of the digits 1 to n, n <= 9. The caller frees it. */
char *get_permutation(int n, int k);
//// v1
static void swap(char *a, char *b) {
    char t = *a;
    *a = *b;
    *b = t;
}

static void next(char *a, int n) {
    int i = n - 2, j = n - 1;
    while (a[i] > a[i + 1]) i--;
    while (a[j] < a[i]) j--;
    swap(&a[i], &a[j]);
    for (int l = i + 1, r = n - 1; l < r; l++, r--) swap(&a[l], &a[r]);
}

char *get_permutation(int n, int k) {
    char *digits = copy_mem("123456789", n);
    for (int step = 1; step < k; step++) next(digits, n);
    return digits;
}
//// v2
char *get_permutation(int n, int k) {
    char digits[] = "123456789", *out = xmalloc((size_t)n + 1);
    int block = 1; /* number of permutations with the same digits so far */
    for (int i = 2; i <= n; i++) block *= i;
    k--;
    for (int i = 0; i < n; i++) {
        block /= n - i;
        char *digit = digits + k / block;
        out[i] = *digit;
        memmove(digit, digit + 1, strlen(digit)); /* with the '\0' at the end */
        k %= block;
    }
    out[n] = '\0';
    return out;
}
//// test
TEST(finds) {
    CHECK_STR_FREE("213", get_permutation(3, 3));
    CHECK_STR_FREE("2314", get_permutation(4, 9));
    CHECK_STR_FREE("123", get_permutation(3, 1));
    CHECK_STR_FREE("321", get_permutation(3, 6));
    CHECK_STR_FREE("1", get_permutation(1, 1));
    CHECK_STR_FREE("987654321", get_permutation(9, 362880));
}
