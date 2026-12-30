//// h
/* Writes to range the shortest range {from, to} that contains a number of each of the k sorted lists; the first one if several. */
void smallest_range(const Vec *lists, int k, int range[2]);
//// v1
typedef struct {
    int value, list;
} Item;

static int by_value(const void *a, const void *b) {
    return cmp_int(&((const Item *)a)->value, &((const Item *)b)->value);
}

void smallest_range(const Vec *lists, int k, int range[2]) {
    int total = 0, size = 0, left = 0, missing = k;
    for (int i = 0; i < k; i++) total += lists[i].len;
    Item *all = xmalloc((size_t)total * sizeof *all);
    int *count = xcalloc((size_t)k, sizeof *count); /* numbers of each list in the window */
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < lists[i].len; j++) all[size++] = (Item){lists[i].data[j], i};
    }
    qsort(all, (size_t)total, sizeof *all, by_value);
    long long best = LLONG_MAX;
    for (int right = 0; right < total; right++) {
        if (count[all[right].list]++ == 0) missing--;
        for (; missing == 0; left++) {
            long long length = (long long)all[right].value - all[left].value;
            if (length < best) {
                best = length;
                range[0] = all[left].value;
                range[1] = all[right].value;
            }
            if (--count[all[left].list] == 0) missing++;
        }
    }
    free(all);
    free(count);
}
//// v2
void smallest_range(const Vec *lists, int k, int range[2]) {
    Heap heap = {0}; /* the current number of each list, its list and its index */
    int max = INT_MIN;
    for (int i = 0; i < k; i++) {
        heap_push(&heap, lists[i].data[0], i, 0);
        max = imax(max, lists[i].data[0]);
    }
    range[0] = (int)heap_top(&heap).key;
    range[1] = max;
    while (true) {
        HeapItem min = heap_pop(&heap);
        if (max - min.key < (long long)range[1] - range[0]) {
            range[0] = (int)min.key;
            range[1] = max;
        }
        const Vec *list = &lists[min.key2];
        long long next = min.value + 1;
        if (next == list->len) break; /* no number of this list is left */
        heap_push(&heap, list->data[next], min.key2, next);
        max = imax(max, list->data[next]);
    }
    heap_free(&heap);
}
//// test
#define LISTED(...) {.data = (int[]){__VA_ARGS__}, .len = COUNT(int, __VA_ARGS__)}

TEST(examples) {
    int range[2];
    Vec one[] = {LISTED(4, 10, 15, 24, 26), LISTED(0, 9, 12, 20), LISTED(5, 18, 22, 30)};
    smallest_range(one, 3, range);
    CHECK_ARR(range, 2, 20, 24);
    Vec two[] = {LISTED(1, 2, 3), LISTED(1, 2, 3), LISTED(1, 2, 3)};
    smallest_range(two, 3, range);
    CHECK_ARR(range, 2, 1, 1);
    Vec three[] = {LISTED(7)}, four[] = {LISTED(1, 3), LISTED(10, 20)};
    smallest_range(three, 1, range);
    CHECK_ARR(range, 2, 7, 7);
    smallest_range(four, 2, range);
    CHECK_ARR(range, 2, 3, 10);
}
