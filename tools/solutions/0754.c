//// h
/* Move i goes i steps to the left or right, starting at 0. Returns the fewest moves to reach target (not 0). */
int reach_number(int target);
//// v1
int reach_number(int target) {
    int distance = abs(target), sum = 0, k = 0;
    while (sum < distance || (sum - distance) % 2 != 0) sum += ++k;
    return k;
}
//// v2
int reach_number(int target) {
    long long distance = abs(target);
    long long k = (long long)ceil((sqrt(8.0 * (double)distance + 1) - 1) / 2);
    while ((k * (k + 1) / 2 - distance) % 2 != 0) k++;
    return (int)k;
}
//// test
TEST(examples) {
    CHECK_INT(3, reach_number(2));
    CHECK_INT(2, reach_number(3));
    CHECK_INT(1, reach_number(-1));
    CHECK_INT(5, reach_number(5));
    CHECK_INT(44723, reach_number(1000000000));
}
