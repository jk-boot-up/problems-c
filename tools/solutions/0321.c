//// h
/*
 * Takes k digits from the two arrays, those of one array in their order, and writes the largest number they can form to out.
 * k is at most m + n.
 */
void max_number(const int *nums1, int m, const int *nums2, int n, int k, int *out);
//// v1
typedef struct {
    const int *a, *b;
    int m, n, k;
    int *digits, *best;
} Search;

static bool larger(const int *x, const int *y, int k) {
    int i = 0;
    while (i < k && x[i] == y[i]) i++;
    return i < k && x[i] > y[i];
}

/* Chooses the next digit from a[i] or b[j] on. */
static void pick(Search *s, int i, int j, int size) {
    if (size == s->k) {
        if (larger(s->digits, s->best, s->k)) memcpy(s->best, s->digits, (size_t)s->k * sizeof(int));
        return;
    }
    int spare = s->m - i + s->n - j - (s->k - size), top = -1; /* so many digits may be skipped */
    for (int x = i; x < s->m && x - i <= spare; x++) top = imax(top, s->a[x]);
    for (int x = j; x < s->n && x - j <= spare; x++) top = imax(top, s->b[x]);
    s->digits[size] = top;
    for (int x = i; x < s->m && x - i <= spare; x++) {
        if (s->a[x] == top) pick(s, x + 1, j, size + 1);
    }
    for (int x = j; x < s->n && x - j <= spare; x++) {
        if (s->b[x] == top) pick(s, i, x + 1, size + 1);
    }
}

void max_number(const int *nums1, int m, const int *nums2, int n, int k, int *out) {
    Search s = {nums1, nums2, m, n, k, xmalloc((size_t)k * sizeof(int)), out};
    for (int i = 0; i < k; i++) out[i] = -1; /* smaller than every number */
    pick(&s, 0, 0, 0);
    free(s.digits);
}
//// v2
/* Writes the largest subsequence of the given size to out. */
static void largest(const int *a, int n, int size, int *out) {
    int top = 0, spare = n - size;
    for (int i = 0; i < n; i++) {
        while (top > 0 && spare > 0 && out[top - 1] < a[i]) {
            top--;
            spare--;
        }
        if (top < size) out[top++] = a[i];
        else spare--;
    }
}

/* Returns whether a with m digits is not smaller than b with n digits; at the first difference, a missing digit loses. */
static bool greater(const int *a, int m, const int *b, int n) {
    while (m > 0 && n > 0 && *a == *b) {
        a++, m--;
        b++, n--;
    }
    return n == 0 || (m > 0 && *a > *b);
}

void max_number(const int *nums1, int m, const int *nums2, int n, int k, int *out) {
    size_t size = (size_t)k * sizeof(int);
    int *a = xmalloc(size), *b = xmalloc(size), *merged = xmalloc(size);
    memset(out, 0, size);
    for (int from1 = imax(0, k - n); from1 <= imin(k, m); from1++) {
        int from2 = k - from1;
        largest(nums1, m, from1, a);
        largest(nums2, n, from2, b);
        for (int x = 0, i = 0, j = 0; x < k; x++) {
            merged[x] = greater(a + i, from1 - i, b + j, from2 - j) ? a[i++] : b[j++];
        }
        if (greater(merged, k, out, k)) memcpy(out, merged, size);
    }
    free(a);
    free(b);
    free(merged);
}
//// test
TEST(examples) {
    int out[5];
    max_number(INTS(3, 4, 6, 5), INTS(9, 1, 2, 5, 8, 3), 5, out);
    CHECK_ARR(out, 5, 9, 8, 6, 5, 3);
    max_number(INTS(6, 7), INTS(6, 0, 4), 5, out);
    CHECK_ARR(out, 5, 6, 7, 6, 0, 4);
    max_number(INTS(3, 9), INTS(8, 9), 3, out);
    CHECK_ARR(out, 3, 9, 8, 9);
    max_number(INTS(0), INTS(0), 1, out);
    CHECK_ARR(out, 1, 0);
}
