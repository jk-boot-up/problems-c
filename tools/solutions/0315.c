//// h
/* Writes to out[i] how many numbers behind nums[i] are smaller than it. */
void count_smaller(const int *nums, int n, int *out);
//// v1
void count_smaller(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) {
        out[i] = 0;
        for (int j = i + 1; j < n; j++) out[i] += nums[j] < nums[i];
    }
}
//// v2
typedef struct {
    const int *nums;
    int *idx; /* the indices, sorted by their numbers */
    int *buf;
    int *count;
} Sorter;

static void sort(Sorter *s, int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2, i = lo, j = mid + 1, k = lo;
    sort(s, lo, mid);
    sort(s, mid + 1, hi);
    while (i <= mid || j <= hi) {
        if (j > hi || (i <= mid && s->nums[s->idx[i]] <= s->nums[s->idx[j]])) {
            s->count[s->idx[i]] += j - (mid + 1); /* these numbers of the right half are smaller */
            s->buf[k++] = s->idx[i++];
        } else {
            s->buf[k++] = s->idx[j++];
        }
    }
    memcpy(s->idx + lo, s->buf + lo, (size_t)(hi - lo + 1) * sizeof *s->idx);
}

void count_smaller(const int *nums, int n, int *out) {
    size_t size = (size_t)n * sizeof(int);
    Sorter s = {nums, xmalloc(size), xmalloc(size), out};
    for (int i = 0; i < n; i++) {
        s.idx[i] = i;
        out[i] = 0;
    }
    sort(&s, 0, n - 1);
    free(s.idx);
    free(s.buf);
}
//// test
TEST(examples) {
    int out[4];
    count_smaller(INTS(5, 2, 6, 1), out);
    CHECK_ARR(out, 4, 2, 1, 1, 0);
    count_smaller(INTS(-1), out);
    CHECK_ARR(out, 1, 0);
    count_smaller(INTS(-1, -1), out);
    CHECK_ARR(out, 2, 0, 0);
    count_smaller(INTS(2, 0, 1), out);
    CHECK_ARR(out, 3, 2, 0, 0);
}

TEST(matches_brute_force) {
    enum { N = 300 };
    int a[N], out[N];
    unsigned seed = 3;
    for (int i = 0; i < N; i++) {
        seed = seed * 1103515245u + 12345u;
        a[i] = (int)(seed / 65536 % 41) - 20;
    }
    count_smaller(a, N, out);
    for (int i = 0; i < N; i++) {
        int count = 0;
        for (int j = i + 1; j < N; j++) count += a[j] < a[i];
        CHECK_INT(count, out[i]);
    }
}
