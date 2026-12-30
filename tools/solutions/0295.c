//// h
/* Collects numbers and knows their median. Release it with median_finder_free. */
typedef struct MedianFinder MedianFinder;

MedianFinder *median_finder_create(void);
void median_finder_add_num(MedianFinder *m, int num);
/* At least one number must have been added. */
double median_finder_find_median(const MedianFinder *m);
void median_finder_free(MedianFinder *m);
//// v1
struct MedianFinder {
    Vec sorted;
};

MedianFinder *median_finder_create(void) { return xcalloc(1, sizeof(MedianFinder)); }

void median_finder_add_num(MedianFinder *m, int num) {
    int lo = 0, hi = m->sorted.len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (m->sorted.data[mid] < num) lo = mid + 1; else hi = mid;
    }
    vec_push(&m->sorted, num); /* makes room; now shift the larger values */
    int *data = m->sorted.data;
    memmove(data + lo + 1, data + lo, (size_t)(m->sorted.len - 1 - lo) * sizeof *data);
    data[lo] = num;
}

double median_finder_find_median(const MedianFinder *m) {
    int n = m->sorted.len;
    const int *data = m->sorted.data;
    return n % 2 == 1 ? data[n / 2] : (data[n / 2 - 1] + (double)data[n / 2]) / 2;
}

void median_finder_free(MedianFinder *m) {
    vec_free(&m->sorted);
    free(m);
}
//// v2
struct MedianFinder {
    Heap low;  /* the smaller half, with negated keys so that its largest value is on top */
    Heap high; /* the larger half, its smallest value on top */
};

MedianFinder *median_finder_create(void) { return xcalloc(1, sizeof(MedianFinder)); }

void median_finder_add_num(MedianFinder *m, int num) {
    heap_push(&m->low, -(long long)num, 0, 0);
    heap_push(&m->high, -heap_pop(&m->low).key, 0, 0);
    if (m->high.len > m->low.len) heap_push(&m->low, -heap_pop(&m->high).key, 0, 0);
}

double median_finder_find_median(const MedianFinder *m) {
    double low = (double)-heap_top(&m->low).key;
    return m->low.len > m->high.len ? low : (low + (double)heap_top(&m->high).key) / 2;
}

void median_finder_free(MedianFinder *m) {
    heap_free(&m->low);
    heap_free(&m->high);
    free(m);
}
//// test
TEST(example) {
    MedianFinder *m = median_finder_create();
    median_finder_add_num(m, 1);
    median_finder_add_num(m, 2);
    CHECK_NEAR(1.5, median_finder_find_median(m));
    median_finder_add_num(m, 3);
    CHECK_NEAR(2.0, median_finder_find_median(m));
    median_finder_free(m);
}

TEST(unsorted_stream) {
    MedianFinder *m = median_finder_create();
    int stream[] = {5, 15, 1, 3, 8, 7, 9, 10};
    double expected[] = {5, 10, 5, 4, 5, 6, 7, 7.5};
    for (int i = 0; i < 8; i++) {
        median_finder_add_num(m, stream[i]);
        CHECK_NEAR(expected[i], median_finder_find_median(m));
    }
    median_finder_free(m);
}
