//// h
/*
 * One operation divides a bag of balls into two. Returns the smallest possible size of the largest bag after at most
 * max_operations operations.
 */
int minimum_size(const int *nums, int n, int max_operations);
//// v1
/* Adds a bag that is divided into the given number of parts. */
static void add_bag(Heap *bags, long long size, long long parts) {
    long long largest = (size - 1) / parts + 1; /* rounded up */
    heap_push(bags, -largest, size, parts);
}

int minimum_size(const int *nums, int n, int max_operations) {
    Heap bags = {0}; /* the one with the largest part on top */
    for (int i = 0; i < n; i++) add_bag(&bags, nums[i], 1);
    for (int k = 0; k < max_operations; k++) {
        HeapItem bag = heap_pop(&bags);
        add_bag(&bags, bag.key2, bag.value + 1);
    }
    int result = (int)-heap_top(&bags).key;
    heap_free(&bags);
    return result;
}
//// v2
int minimum_size(const int *nums, int n, int max_operations) {
    int lo = 1, hi = 1;
    for (int i = 0; i < n; i++) hi = imax(hi, nums[i]);
    while (lo < hi) {
        int limit = lo + (hi - lo) / 2;
        long long operations = 0;
        for (int i = 0; i < n; i++) operations += (nums[i] - 1) / limit;
        if (operations <= max_operations) hi = limit; else lo = limit + 1;
    }
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(3, minimum_size(INTS(9), 2));
    CHECK_INT(2, minimum_size(INTS(2, 4, 8, 2), 4));
    CHECK_INT(7, minimum_size(INTS(7, 17), 2));
    CHECK_INT(500000000, minimum_size(INTS(1000000000, 1000000000), 2));
}
