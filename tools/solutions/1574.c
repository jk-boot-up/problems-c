//// h
/* Returns the length of the shortest contiguous part (it can be empty) after whose removal the array never falls. */
int find_length_of_shortest_subarray(const int *arr, int n);
//// v1
int find_length_of_shortest_subarray(const int *arr, int n) {
    int start = n - 1; /* the sorted end begins here */
    while (start > 0 && arr[start - 1] <= arr[start]) start--;
    int best = start;
    for (int left = 0; left < start && (left == 0 || arr[left - 1] <= arr[left]); left++) {
        int lo = start, hi = n; /* search the first number of the end that is not smaller than arr[left] */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (arr[mid] >= arr[left]) hi = mid; else lo = mid + 1;
        }
        best = imin(best, lo - left - 1);
    }
    return best;
}
//// v2
int find_length_of_shortest_subarray(const int *arr, int n) {
    int right = n - 1;
    while (right > 0 && arr[right - 1] <= arr[right]) right--;
    int best = right;
    for (int left = 0; left < right && (left == 0 || arr[left - 1] <= arr[left]); left++) {
        while (right < n && arr[right] < arr[left]) right++;
        best = imin(best, right - left - 1);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(3, find_length_of_shortest_subarray(INTS(1, 2, 3, 10, 4, 2, 3, 5)));
    CHECK_INT(4, find_length_of_shortest_subarray(INTS(5, 4, 3, 2, 1)));
    CHECK_INT(0, find_length_of_shortest_subarray(INTS(1, 2, 3)));
    CHECK_INT(1, find_length_of_shortest_subarray(INTS(1, 3, 2, 4)));
    CHECK_INT(0, find_length_of_shortest_subarray(INTS(7)));
}
