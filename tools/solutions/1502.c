//// h
/* Returns whether the n >= 2 numbers can be put in an order in which all neighbours have the same difference. */
bool can_make_arithmetic_progression(const int *arr, int n);
//// v1
bool can_make_arithmetic_progression(const int *arr, int n) {
    int *sorted = copy_ints(arr, n);
    sort_ints(sorted, n);
    bool possible = true;
    for (int i = 2; i < n; i++) possible &= sorted[i] - sorted[i - 1] == sorted[1] - sorted[0];
    free(sorted);
    return possible;
}
//// v2
/* Puts x at the index (x - min) / step for each number x; returns false if this is not possible. */
static bool place_all(int *a, int n, int min, int step) {
    for (int i = 0; i < n;) {
        if ((a[i] - min) % step != 0) return false;
        int place = (a[i] - min) / step;
        if (place == i) {
            i++;
            continue;
        }
        if (a[place] == a[i]) return false;
        swap_int(&a[place], &a[i]);
    }
    return true;
}

bool can_make_arithmetic_progression(const int *arr, int n) {
    int min = arr[0], max = arr[0];
    for (int i = 0; i < n; i++) {
        min = imin(min, arr[i]);
        max = imax(max, arr[i]);
    }
    if (min == max) return true;
    if ((max - min) % (n - 1) != 0) return false;
    int *copy = copy_ints(arr, n);
    bool possible = place_all(copy, n, min, (max - min) / (n - 1));
    free(copy);
    return possible;
}
//// sub
**O(1)** — in place. => **O(n)** — the copy in which the numbers are swapped.
//// test
TEST(examples) {
    CHECK(can_make_arithmetic_progression(INTS(3, 5, 1)));
    CHECK(!can_make_arithmetic_progression(INTS(1, 2, 4)));
    CHECK(can_make_arithmetic_progression(INTS(7, 7, 7)));
    CHECK(!can_make_arithmetic_progression(INTS(1, 3, 3, 7)));
    CHECK(can_make_arithmetic_progression(INTS(20, -10, 0, 10, -20)));
}
