//// h
/* Returns whether n is a power of three; 1 is one of them. */
bool is_power_of_three(int n);
//// v1
bool is_power_of_three(int n) {
    if (n <= 0) return false;
    while (n % 3 == 0) n /= 3;
    return n == 1;
}
//// v2
bool is_power_of_three(int n) {
    return n > 0 && 1162261467 % n == 0; /* 3^19, the largest power of three that fits */
}
//// test
TEST(check) {
    int powers[] = {1, 3, 27, 1162261467}, others[] = {0, -1, -27, 45, 6, INT_MAX};
    for (int i = 0; i < 4; i++) CHECK(is_power_of_three(powers[i]));
    for (int i = 0; i < 6; i++) CHECK(!is_power_of_three(others[i]));
}
