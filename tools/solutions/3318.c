//// h
/*
 * The x-sum of an array keeps only its x most frequent numbers (of equally frequent ones the larger) and adds up all their
 * copies. Writes the x-sums of the n - k + 1 contiguous parts of length k to out. All numbers are from 1 to 50.
 */
void find_x_sum(const int *nums, int n, int k, int x, int *out);
//// v1
void find_x_sum(const int *nums, int n, int k, int x, int *out) {
    for (int start = 0; start + k <= n; start++) {
        int count[51] = {0};
        for (int i = start; i < start + k; i++) count[nums[i]]++;
        out[start] = 0;
        for (int taken = 0; taken < x; taken++) {
            int best = 0;
            for (int v = 1; v <= 50; v++) {
                if (count[v] >= count[best]) best = v;
            }
            out[start] += count[best] * best;
            count[best] = 0;
        }
    }
}
//// v2
enum { BASE = 100 }; /* a pair is stored as BASE * count + value, so larger ones are more important */

typedef struct {
    Vec top, rest; /* sorted pairs */
    int count[51], sum, x;
} Window;

static int product(int pair) { return pair / BASE * (pair % BASE); }

/* Returns the index of the first pair that is not smaller. */
static int lower_bound(const Vec *pairs, int pair) {
    int lo = 0, hi = pairs->len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (pairs->data[mid] >= pair) hi = mid; else lo = mid + 1;
    }
    return lo;
}

static void insert(Vec *pairs, int pair) {
    int at = lower_bound(pairs, pair);
    vec_push(pairs, pair);
    memmove(pairs->data + at + 1, pairs->data + at, (size_t)(pairs->len - 1 - at) * sizeof *pairs->data);
    pairs->data[at] = pair;
}

/* Removes the pair and returns whether it was there. */
static bool erase(Vec *pairs, int pair) {
    int at = lower_bound(pairs, pair);
    if (at == pairs->len || pairs->data[at] != pair) return false;
    pairs->len--;
    memmove(pairs->data + at, pairs->data + at + 1, (size_t)(pairs->len - at) * sizeof *pairs->data);
    return true;
}

/* Moves the best pair of the rest to the top. */
static void raise_best(Window *w) {
    int best = vec_pop(&w->rest);
    w->sum += product(best);
    insert(&w->top, best);
}

static void change(Window *w, int value, int by) {
    int old = BASE * w->count[value] + value;
    if (erase(&w->top, old)) w->sum -= product(old);
    else erase(&w->rest, old);
    w->count[value] += by;
    if (w->count[value] > 0) insert(&w->rest, BASE * w->count[value] + value);
    if (w->top.len < w->x && w->rest.len > 0) raise_best(w);
    if (w->rest.len > 0 && vec_top(&w->rest) > w->top.data[0]) {
        int weakest = w->top.data[0];
        erase(&w->top, weakest);
        w->sum -= product(weakest);
        raise_best(w);
        insert(&w->rest, weakest);
    }
}

void find_x_sum(const int *nums, int n, int k, int x, int *out) {
    Window w = {.x = x};
    for (int i = 0; i < n; i++) {
        change(&w, nums[i], 1);
        if (i >= k) change(&w, nums[i - k], -1);
        if (i >= k - 1) out[i - k + 1] = w.sum;
    }
    vec_free(&w.top);
    vec_free(&w.rest);
}
//// sub
Two sorted sets => Two sorted arrays
One set holds the x most important values with their sum, the other one holds the rest. => One array holds the x most important values with their sum, the other one holds the rest.
Remove the pair (count, value) from its set, => Remove the pair (count, value) from its array,
the top set has at most `x` pairs, and none in the other set is more important. The sum of the top set is kept up to date. This also works for the large version of the problem. => the top array has at most `x` pairs, and none in the other one is more important. The sum of the top array is kept up to date. For the large version of the problem, balanced trees would take the place of the arrays.
* Time: **O(n log k)** — a constant number of set operations per step. => * Time: **O(n · k)** — a constant number of insertions and removals per step; each one is a binary search and a shift of at most `k` pairs.
A.arr('top set', => A.arr('top',
A.arr('other set', => A.arr('rest',
//// test
TEST(examples) {
    int out[5];
    find_x_sum(INTS(1, 1, 2, 2, 3, 4, 2, 3), 6, 2, out);
    CHECK_ARR(out, 3, 6, 10, 12);
    find_x_sum(INTS(3, 8, 7, 8, 7, 5), 2, 2, out);
    CHECK_ARR(out, 5, 11, 15, 15, 15, 12);
    find_x_sum(INTS(5), 1, 1, out);
    CHECK_ARR(out, 1, 5);
    find_x_sum(INTS(2, 2, 1, 3, 5), 3, 1, out);
    CHECK_ARR(out, 3, 4, 3, 5);
}

TEST(matches_counting) {
    enum { N = 50, X = 3 };
    int nums[N], out[N];
    unsigned seed = 3;
    for (int i = 0; i < N; i++) {
        seed = seed * 1103515245u + 12345u;
        nums[i] = 1 + (int)(seed / 65536 % 8);
    }
    for (int k = X; k <= N; k++) {
        find_x_sum(nums, N, k, X, out);
        for (int start = 0; start + k <= N; start++) {
            int count[9] = {0}, sum = 0;
            for (int i = start; i < start + k; i++) count[nums[i]]++;
            for (int v = 1; v <= 8; v++) {
                int better = 0;
                for (int u = 1; u <= 8; u++) better += count[u] > count[v] || (count[u] == count[v] && u > v);
                if (better < X) sum += v * count[v];
            }
            CHECK_INT(sum, out[start]);
        }
    }
}
