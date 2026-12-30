//// h
/*
 * One operation replaces the leftmost neighbouring pair with the smallest sum by this sum. Returns the number of operations
 * until the array is sorted (equal neighbours are fine).
 */
int minimum_pair_removal(const int *nums, int n);
//// v1
int minimum_pair_removal(const int *nums, int n) {
    int *list = copy_ints(nums, n), size = n;
    while (true) {
        bool sorted = true;
        int best = 0;
        for (int i = 0; i + 1 < size; i++) {
            sorted &= list[i] <= list[i + 1];
            if (list[i] + list[i + 1] < list[best] + list[best + 1]) best = i;
        }
        if (sorted) break;
        list[best] += list[best + 1];
        size--;
        memmove(list + best + 1, list + best + 2, (size_t)(size - best - 1) * sizeof *list);
    }
    free(list);
    return n - size;
}
//// v2
typedef struct {
    long long value;
    int before, after; /* indices of the neighbours */
    bool gone;
} Item;

int minimum_pair_removal(const int *nums, int n) {
    Item *items = xmalloc((size_t)n * sizeof *items);
    Heap pairs = {0}; /* sum and left index */
    int falls = 0, operations = 0;
    for (int i = 0; i < n; i++) {
        items[i] = (Item){nums[i], i - 1, i + 1, false};
        if (i + 1 == n) break;
        heap_push(&pairs, (long long)nums[i] + nums[i + 1], i, 0);
        falls += nums[i] > nums[i + 1];
    }
    while (falls > 0) {
        HeapItem pair = heap_pop(&pairs);
        Item *a = &items[pair.key2];
        if (a->gone || a->after == n || a->value + items[a->after].value != pair.key) continue; /* outdated */
        Item *b = &items[a->after];
        Item *left = a->before >= 0 ? &items[a->before] : NULL, *right = b->after < n ? &items[b->after] : NULL;
        falls -= (left && left->value > a->value) + (a->value > b->value) + (right && b->value > right->value);
        a->value = pair.key;
        b->gone = true;
        a->after = b->after;
        operations++;
        if (left) {
            falls += left->value > a->value;
            heap_push(&pairs, left->value + a->value, a->before, 0);
        }
        if (right) {
            right->before = (int)pair.key2;
            falls += a->value > right->value;
            heap_push(&pairs, a->value + right->value, pair.key2, 0);
        }
    }
    free(items);
    heap_free(&pairs);
    return operations;
}
//// test
TEST(examples) {
    CHECK_INT(2, minimum_pair_removal(INTS(5, 2, 3, 1)));
    CHECK_INT(0, minimum_pair_removal(INTS(1, 2, 2)));
    CHECK_INT(1, minimum_pair_removal(INTS(2, 1)));
    CHECK_INT(0, minimum_pair_removal(INTS(7)));
    CHECK_INT(4, minimum_pair_removal(INTS(3, -2, 4, -5, 1)));
}
