//// h
/*
 * The k numbers of arr2 are different and all occur in arr1. Sorts arr1 (numbers from 0 to 1000) in the order of arr2; the
 * numbers that are not in arr2 follow in ascending order.
 */
void relative_sort_array(int *arr1, int n, const int *arr2, int k);
//// v1
typedef struct {
    int rank, value;
} Item;

static int by_rank_and_value(const void *a, const void *b) {
    const Item *x = a, *y = b;
    return x->rank != y->rank ? x->rank - y->rank : cmp_int(&x->value, &y->value);
}

void relative_sort_array(int *arr1, int n, const int *arr2, int k) {
    HashMap rank = {0}; /* value -> index in arr2 */
    for (int i = 0; i < k; i++) map_put(&rank, arr2[i], i);
    Item *items = xmalloc((size_t)n * sizeof *items);
    for (int i = 0; i < n; i++) items[i] = (Item){(int)map_get(&rank, arr1[i], k), arr1[i]};
    qsort(items, (size_t)n, sizeof *items, by_rank_and_value);
    for (int i = 0; i < n; i++) arr1[i] = items[i].value;
    map_free(&rank);
    free(items);
}
//// v2
void relative_sort_array(int *arr1, int n, const int *arr2, int k) {
    int count[1001] = {0}, at = 0;
    for (int i = 0; i < n; i++) count[arr1[i]]++;
    for (int i = 0; i < k; i++) {
        for (; count[arr2[i]] > 0; count[arr2[i]]--) arr1[at++] = arr2[i];
    }
    for (int x = 0; x <= 1000; x++) {
        for (; count[x] > 0; count[x]--) arr1[at++] = x;
    }
}
//// sub
**Comparator.** => **Rank first.**
map and boxed copy. => the map and a copy with the ranks.
//// test
TEST(examples) {
    int a[] = {2, 3, 1, 3, 2, 4, 6, 7, 9, 2, 19}, b[] = {28, 6, 22, 8, 44, 17}, c[] = {3, 1, 5};
    relative_sort_array(a, 11, INTS(2, 1, 4, 3, 9, 6));
    CHECK_ARR(a, 11, 2, 2, 2, 1, 4, 3, 3, 9, 6, 7, 19);
    relative_sort_array(b, 6, INTS(22, 28, 8, 6));
    CHECK_ARR(b, 6, 22, 28, 8, 6, 17, 44);
    relative_sort_array(c, 3, INTS(5));
    CHECK_ARR(c, 3, 5, 1, 3);
}
