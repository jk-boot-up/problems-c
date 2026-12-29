//// h
/* Returns whether num >= 1 is the square of an integer. */
bool is_perfect_square(int num);
//// v1
bool is_perfect_square(int num) {
    for (int odd = 1; num > 0; odd += 2) num -= odd;
    return num == 0;
}
//// v2
bool is_perfect_square(int num) {
    int lo = 1, hi = imin(num, 46340); /* the largest root of an int */
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2, square = mid * mid;
        if (square == num) return true;
        if (square < num) lo = mid + 1; else hi = mid - 1;
    }
    return false;
}
//// test
TEST(check) {
    int squares[] = {1, 4, 16, 2147395600, 808201}, others[] = {2, 14, INT_MAX};
    for (int i = 0; i < 5; i++) CHECK(is_perfect_square(squares[i]));
    for (int i = 0; i < 3; i++) CHECK(!is_perfect_square(others[i]));
}
