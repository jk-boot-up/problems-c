//// h
/*
 * arr holds the numbers from 0 to n - 1. Returns into how many parts it can be cut at most so that sorting each part sorts
 * the whole array.
 */
int max_chunks_to_sorted(const int *arr, int n);
//// v1
int max_chunks_to_sorted(const int *arr, int n) {
    Vec maxima = {0}; /* a stack with the largest number of each part */
    for (int i = 0; i < n; i++) {
        int max = arr[i];
        while (maxima.len > 0 && vec_top(&maxima) > arr[i]) max = imax(max, vec_pop(&maxima));
        vec_push(&maxima, max);
    }
    int chunks = maxima.len;
    vec_free(&maxima);
    return chunks;
}
//// v2
int max_chunks_to_sorted(const int *arr, int n) {
    int max = 0, chunks = 0;
    for (int i = 0; i < n; i++) {
        max = imax(max, arr[i]);
        chunks += max == i;
    }
    return chunks;
}
//// test
TEST(examples) {
    CHECK_INT(1, max_chunks_to_sorted(INTS(4, 3, 2, 1, 0)));
    CHECK_INT(4, max_chunks_to_sorted(INTS(1, 0, 2, 3, 4)));
    CHECK_INT(2, max_chunks_to_sorted(INTS(2, 0, 1, 4, 3)));
}
