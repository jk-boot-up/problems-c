//// h
/*
 * A number is balanced if each digit d in it occurs exactly d times. Returns the smallest balanced number above n
 * (0 <= n <= 1,000,000).
 */
int next_beautiful_number(int n);
//// v1
static bool is_balanced(int x) {
    int count[10] = {0};
    for (; x > 0; x /= 10) count[x % 10]++;
    if (count[0] > 0) return false;
    for (int d = 1; d < 10; d++) {
        if (count[d] > 0 && count[d] != d) return false;
    }
    return true;
}

int next_beautiful_number(int n) {
    int x = n + 1;
    while (!is_balanced(x)) x++;
    return x;
}
//// v2
/*
 * Returns the smallest balanced number above the limit that starts with the digits of number, which are counted in count,
 * and has left further digits; or 0.
 */
static int build(int number, int left, int limit, int count[10]) {
    int missing = 0;
    for (int d = 1; d < 10; d++) {
        if (count[d] > d) return 0;
        if (count[d] > 0) missing += d - count[d];
    }
    if (missing > left) return 0;
    if (left == 0) return number > limit ? number : 0;
    int found = 0;
    for (int d = 1; d < 10 && found == 0; d++) {
        count[d]++;
        found = build(10 * number + d, left - 1, limit, count);
        count[d]--;
    }
    return found;
}

int next_beautiful_number(int n) {
    int count[10] = {0}, length = 1, found;
    for (int rest = n; rest >= 10; rest /= 10) length++;
    while ((found = build(0, length, n, count)) == 0) length++;
    return found;
}
//// test
TEST(examples) {
    CHECK_INT(22, next_beautiful_number(1));
    CHECK_INT(1333, next_beautiful_number(1000));
    CHECK_INT(3133, next_beautiful_number(3000));
    CHECK_INT(1, next_beautiful_number(0));
    CHECK_INT(1224444, next_beautiful_number(1000000));
    CHECK_INT(122, next_beautiful_number(22));
}
