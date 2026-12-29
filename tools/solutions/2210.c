//// h
/*
 * A hill is higher than the closest different numbers on both sides, a valley is lower; equal neighbours belong together.
 * Returns the number of hills and valleys.
 */
int count_hill_valley(const int *nums, int n);
//// v1
int count_hill_valley(const int *nums, int n) {
    int count = 0;
    for (int i = 1; i < n; i++) {
        if (nums[i] == nums[i - 1]) continue;
        int right = i;
        while (right < n && nums[right] == nums[i]) right++;
        if (right == n) break;
        count += (nums[i - 1] < nums[i]) == (nums[right] < nums[i]);
    }
    return count;
}
//// v2
int count_hill_valley(const int *nums, int n) {
    int count = 0, left = nums[0];
    for (int i = 1; i < n - 1; i++) {
        int x = nums[i], right = nums[i + 1];
        if (x == right) continue;
        count += (left < x && right < x) || (left > x && right > x);
        left = x;
    }
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(3, count_hill_valley(INTS(2, 4, 1, 1, 6, 5)));
    CHECK_INT(0, count_hill_valley(INTS(6, 6, 5, 5, 4, 1)));
    CHECK_INT(0, count_hill_valley(INTS(1, 1, 1)));
}
