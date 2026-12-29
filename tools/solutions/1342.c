//// h
/* An even number is halved and an odd one reduced by 1. Returns the number of steps from num >= 0 down to 0. */
int number_of_steps(int num);
//// v1
int number_of_steps(int num) {
    int steps = 0;
    while (num > 0) {
        num = num % 2 == 0 ? num / 2 : num - 1;
        steps++;
    }
    return steps;
}
//// v2
int number_of_steps(int num) {
    if (num == 0) return 0;
    int ones = 0, length = 0;
    for (; num > 0; num >>= 1) {
        ones += num & 1;
        length++;
    }
    return ones + length - 1;
}
//// test
TEST(steps) {
    CHECK_INT(6, number_of_steps(14));
    CHECK_INT(4, number_of_steps(8));
    CHECK_INT(12, number_of_steps(123));
    CHECK_INT(0, number_of_steps(0));
}
//// sub
two processor instructions. => at most 31 steps, one per bit.
