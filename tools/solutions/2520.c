//// h
/* Returns how many digits of num divide it; equal digits count separately. No digit is 0. */
int count_digits(int num);
//// v1
int count_digits(int num) {
    int times[10] = {0}, count = 0;
    for (int rest = num; rest > 0; rest /= 10) times[rest % 10]++;
    for (int d = 1; d < 10; d++) {
        if (times[d] > 0 && num % d == 0) count += times[d];
    }
    return count;
}
//// v2
int count_digits(int num) {
    int count = 0;
    for (int rest = num; rest > 0; rest /= 10) count += num % (rest % 10) == 0;
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(1, count_digits(7));
    CHECK_INT(2, count_digits(121));
    CHECK_INT(4, count_digits(1248));
    CHECK_INT(0, count_digits(757));
}
