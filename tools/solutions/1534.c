//// h
/*
 * Returns the number of triples i < j < k in which the numbers i and j differ by at most a, j and k by at most b, and i and k
 * by at most c. All numbers are from 0 to 1000.
 */
int count_good_triplets(const int *arr, int n, int a, int b, int c);
//// v1
int count_good_triplets(const int *arr, int n, int a, int b, int c) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (abs(arr[i] - arr[j]) > a) continue;
            for (int k = j + 1; k < n; k++) total += abs(arr[j] - arr[k]) <= b && abs(arr[i] - arr[k]) <= c;
        }
    }
    return total;
}
//// v2
int count_good_triplets(const int *arr, int n, int a, int b, int c) {
    enum { MAX = 1000 };
    int up_to[MAX + 2] = {0}, total = 0; /* up_to[v + 1]: earlier numbers of at most v */
    for (int j = 0; j < n; j++) {
        for (int k = j + 1; k < n; k++) {
            if (abs(arr[j] - arr[k]) > b) continue;
            int low = imax(0, imax(arr[j] - a, arr[k] - c)), high = imin(MAX, imin(arr[j] + a, arr[k] + c));
            if (low <= high) total += up_to[high + 1] - up_to[low];
        }
        for (int v = arr[j]; v <= MAX; v++) up_to[v + 1]++;
    }
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(4, count_good_triplets(INTS(3, 0, 1, 1, 9, 7), 7, 2, 3));
    CHECK_INT(0, count_good_triplets(INTS(1, 1, 2, 2, 3), 0, 0, 1));
    CHECK_INT(4, count_good_triplets(INTS(5, 5, 5, 5), 0, 0, 0));
}
