//// h
/* Returns whether n is a power of four; 1 is one of them. */
bool is_power_of_four(int n);
//// v1
bool is_power_of_four(int n) {
    if (n <= 0) return false;
    while (n % 4 == 0) n /= 4;
    return n == 1;
}
//// v2
bool is_power_of_four(int n) {
    return n > 0 && (n & (n - 1)) == 0 && (n & 0x55555555) != 0;
}
//// test
TEST(check) {
    int powers[] = {1, 4, 16, 1073741824}, others[] = {2, 8, 5, 0, -4, INT_MIN};
    for (int i = 0; i < 4; i++) CHECK(is_power_of_four(powers[i]));
    for (int i = 0; i < 6; i++) CHECK(!is_power_of_four(others[i]));
}
