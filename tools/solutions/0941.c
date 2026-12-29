//// h
/* Returns whether the numbers rise strictly up to a peak, which is not at an end, and then fall strictly. */
bool valid_mountain_array(const int *arr, int n);
//// v1
bool valid_mountain_array(const int *arr, int n) {
    int i = 0, last = n - 1;
    while (i < last && arr[i] < arr[i + 1]) i++;
    if (i == 0 || i == last) return false;
    while (i < last && arr[i] > arr[i + 1]) i++;
    return i == last;
}
//// v2
bool valid_mountain_array(const int *arr, int n) {
    int left = 0, right = n - 1;
    while (left + 1 < n && arr[left] < arr[left + 1]) left++;
    while (right > 0 && arr[right - 1] > arr[right]) right--;
    return left == right && left > 0 && right < n - 1;
}
//// test
TEST(examples) {
    CHECK(!valid_mountain_array(INTS(2, 1)));
    CHECK(!valid_mountain_array(INTS(3, 5, 5)));
    CHECK(valid_mountain_array(INTS(0, 3, 2, 1)));
    CHECK(!valid_mountain_array(INTS(1, 2, 3)));
    CHECK(!valid_mountain_array(INTS(5)));
    CHECK(!valid_mountain_array(INTS(1, 3, 2, 4, 1)));
}
