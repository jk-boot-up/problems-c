//// h
/*
 * Returns the largest number of contiguous chunks into which the array can be cut so that sorting each chunk sorts the whole
 * array.
 */
int max_chunks_to_sorted(const int *arr, int n);
//// v1
int max_chunks_to_sorted(const int *arr, int n) {
    int *sorted = copy_ints(arr, n), chunks = 0;
    sort_ints(sorted, n);
    long long difference = 0; /* of the sums so far */
    for (int i = 0; i < n; i++) {
        difference += arr[i] - sorted[i];
        chunks += difference == 0;
    }
    free(sorted);
    return chunks;
}
//// v2
int max_chunks_to_sorted(const int *arr, int n) {
    int *min = copy_ints(arr, n), chunks = 1; /* smallest number from each index on */
    for (int i = n - 2; i >= 0; i--) min[i] = imin(min[i], min[i + 1]);
    for (int i = 0, max = arr[0]; i < n - 1; i++) {
        max = imax(max, arr[i]);
        chunks += max <= min[i + 1];
    }
    free(min);
    return chunks;
}
//// v3
int max_chunks_to_sorted(const int *arr, int n) {
    Vec maxima = {0}; /* of the chunks */
    for (int i = 0; i < n; i++) {
        int max = maxima.len == 0 ? arr[i] : imax(arr[i], vec_top(&maxima));
        while (maxima.len > 0 && vec_top(&maxima) > arr[i]) vec_pop(&maxima);
        vec_push(&maxima, max);
    }
    int chunks = maxima.len;
    vec_free(&maxima);
    return chunks;
}
//// test
TEST(examples) {
    CHECK_INT(1, max_chunks_to_sorted(INTS(5, 4, 3, 2, 1)));
    CHECK_INT(4, max_chunks_to_sorted(INTS(2, 1, 3, 4, 4)));
    CHECK_INT(1, max_chunks_to_sorted(INTS(7)));
    CHECK_INT(3, max_chunks_to_sorted(INTS(1, 4, 2, 3, 6, 5)));
}
