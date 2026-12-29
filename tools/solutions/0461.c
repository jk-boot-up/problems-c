//// h
/* Returns the number of bits in which x and y differ (both >= 0). */
int hamming_distance(int x, int y);
//// v1
int hamming_distance(int x, int y) {
    int distance = 0;
    for (; x > 0 || y > 0; x /= 2, y /= 2) distance += x % 2 != y % 2;
    return distance;
}
//// v2
int hamming_distance(int x, int y) {
    int count = 0;
    for (int z = x ^ y; z != 0; z &= z - 1) count++; /* removes the lowest 1 */
    return count;
}
//// test
TEST(distance) {
    CHECK_INT(2, hamming_distance(1, 4));
    CHECK_INT(1, hamming_distance(3, 1));
    CHECK_INT(0, hamming_distance(0, 0));
    CHECK_INT(31, hamming_distance(0, INT_MAX));
    CHECK_INT(0, hamming_distance(7, 7));
    CHECK_INT(2, hamming_distance(93, 73));
}
