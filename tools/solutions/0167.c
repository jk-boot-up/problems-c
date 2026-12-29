//// h
/* Finds the two values of the sorted array that add up to target and stores their 1-based positions in out. */
void two_sum(const int *numbers, int n, int target, int out[2]);
//// v1
void two_sum(const int *numbers, int n, int target, int out[2]) {
    for (int i = 0; i < n; i++) {
        int want = target - numbers[i], lo = i + 1, hi = n - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (numbers[mid] == want) {
                out[0] = i + 1;
                out[1] = mid + 1;
                return;
            }
            if (numbers[mid] < want) lo = mid + 1; else hi = mid - 1;
        }
    }
}
//// v2
void two_sum(const int *numbers, int n, int target, int out[2]) {
    int l = 0, r = n - 1;
    while (l < r && numbers[l] + numbers[r] != target) {
        if (numbers[l] + numbers[r] < target) {
            l++;
        } else {
            r--;
        }
    }
    out[0] = l + 1;
    out[1] = r + 1;
}
//// test
TEST(example1) {
    int out[2];
    two_sum(INTS(2, 7, 11, 15), 9, out);
    CHECK_ARR(out, 2, 1, 2);
}

TEST(example2) {
    int out[2];
    two_sum(INTS(2, 3, 4), 6, out);
    CHECK_ARR(out, 2, 1, 3);
}

TEST(negatives) {
    int out[2];
    two_sum(INTS(-1, 0), -1, out);
    CHECK_ARR(out, 2, 1, 2);
}
