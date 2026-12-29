//// h
/* Replaces each number by the largest one behind it, and the last number by -1. */
void replace_elements(int *arr, int n);
//// v1
void replace_elements(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        int best = -1;
        for (int j = i + 1; j < n; j++) best = imax(best, arr[j]);
        arr[i] = best;
    }
}
//// v2
void replace_elements(int *arr, int n) {
    int largest = -1; /* of all numbers behind i */
    for (int i = n - 1; i >= 0; i--) {
        int x = arr[i];
        arr[i] = largest;
        largest = imax(largest, x);
    }
}
//// test
TEST(examples) {
    int one[] = {17, 18, 5, 4, 6, 1}, two[] = {400};
    replace_elements(one, 6);
    CHECK_ARR(one, 6, 18, 6, 6, 6, 1, -1);
    replace_elements(two, 1);
    CHECK_ARR(two, 1, -1);
}
