//// h
/* Returns how many different values the bitwise OR has over all contiguous parts of the n numbers (>= 0). */
int subarray_bitwise_ors(const int *arr, int n);
//// v1
int subarray_bitwise_ors(const int *arr, int n) {
    HashMap all = {0};
    for (int i = 0; i < n; i++) {
        int bits = 0;
        for (int j = i; j < n; j++) map_add(&all, bits |= arr[j]);
    }
    int count = all.size;
    map_free(&all);
    return count;
}
//// v2
int subarray_bitwise_ors(const int *arr, int n) {
    HashMap all = {0};
    int ending[32], size = 0; /* the values of all parts that end here; each has more bits than the one before */
    for (int i = 0; i < n; i++) {
        int next[32], count = 0;
        next[count++] = arr[i];
        for (int k = 0; k < size; k++) {
            if ((ending[k] | arr[i]) != next[count - 1]) next[count++] = ending[k] | arr[i];
        }
        for (int k = 0; k < count; k++) map_add(&all, next[k]);
        memcpy(ending, next, sizeof next[0] * (size_t)count);
        size = count;
    }
    int count = all.size;
    map_free(&all);
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(1, subarray_bitwise_ors(INTS(0)));
    CHECK_INT(3, subarray_bitwise_ors(INTS(1, 1, 2)));
    CHECK_INT(6, subarray_bitwise_ors(INTS(1, 2, 4)));
    CHECK_INT(6, subarray_bitwise_ors(INTS(3, 8, 4)));
}

TEST(all_bits) {
    int powers[31];
    for (int i = 0; i < 31; i++) powers[30 - i] = 1 << i;
    CHECK_INT(31 * 32 / 2, subarray_bitwise_ors(powers, 31));
}
