//// h
/* Returns whether n is a power of two; 1 is one of them. */
bool is_power_of_two(int n);
//// v1
bool is_power_of_two(int n) {
    if (n <= 0) return false;
    while (n % 2 == 0) n /= 2;
    return n == 1;
}
//// v2
bool is_power_of_two(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}
//// test
TEST(check) {
    int powers[] = {1, 2, 16, 1073741824}, others[] = {3, 0, -16, INT_MIN, INT_MAX};
    for (int i = 0; i < 4; i++) CHECK(is_power_of_two(powers[i]));
    for (int i = 0; i < 5; i++) CHECK(!is_power_of_two(others[i]));
}
