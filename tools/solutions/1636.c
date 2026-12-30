//// h
/* Writes the numbers (-100 to 100) to out: rare values first, and among equally frequent ones the larger first. */
void frequency_sort(const int *nums, int n, int *out);
//// v1
void frequency_sort(const int *nums, int n, int *out) {
    int count[201] = {0};
    for (int i = 0; i < n; i++) count[nums[i] + 100]++;
    for (int k = 0; k < n;) {
        int best = -1;
        for (int v = 0; v < 201; v++) {
            if (count[v] > 0 && (best < 0 || count[v] <= count[best])) best = v;
        }
        for (; count[best] > 0; count[best]--) out[k++] = best - 100;
    }
}
//// v2
typedef struct {
    int value, count;
} Item;

static int by_count(const void *a, const void *b) {
    const Item *x = a, *y = b;
    return x->count != y->count ? x->count - y->count : y->value - x->value;
}

void frequency_sort(const int *nums, int n, int *out) {
    HashMap count = {0};
    Item *items = xmalloc((size_t)n * sizeof *items);
    for (int i = 0; i < n; i++) ++*map_at(&count, nums[i]);
    for (int i = 0; i < n; i++) items[i] = (Item){nums[i], (int)map_get(&count, nums[i], 0)};
    qsort(items, (size_t)n, sizeof *items, by_count);
    for (int i = 0; i < n; i++) out[i] = items[i].value;
    map_free(&count);
    free(items);
}
//// sub
sort with a comparator: => sort with a comparison function:
counts and boxed numbers => the counts, and each number together with its count
//// test
TEST(examples) {
    int out[9];
    frequency_sort(INTS(1, 1, 2, 2, 2, 3), out);
    CHECK_ARR(out, 6, 3, 1, 1, 2, 2, 2);
    frequency_sort(INTS(2, 3, 1, 3, 2), out);
    CHECK_ARR(out, 5, 1, 3, 3, 2, 2);
    frequency_sort(INTS(-1, 1, -6, 4, 5, -6, 1, 4, 1), out);
    CHECK_ARR(out, 9, 5, -1, 4, 4, -6, -6, 1, 1, 1);
}
