//// h
/* Groups the numbers from 1 to n <= 10,000 by their digit sum. Returns how many groups have the largest size. */
int count_largest_group(int n);
//// v1
enum { SUMS = 9 * 5 + 1 }; /* possible digit sums of numbers with up to five digits */

int count_largest_group(int n) {
    int size[SUMS] = {0}, max = 0, groups = 0;
    for (int i = 1; i <= n; i++) {
        int sum = 0;
        for (int x = i; x > 0; x /= 10) sum += x % 10;
        max = imax(max, ++size[sum]);
    }
    for (int s = 0; s < SUMS; s++) groups += size[s] == max;
    return groups;
}
//// v2
enum { SUMS = 9 * 5 + 1 }; /* possible digit sums of numbers with up to five digits */

int count_largest_group(int n) {
    int smaller[SUMS] = {0}, own = 0; /* prefixes below the one of n by digit sum; digit sum of the prefix of n */
    char digits[12];
    snprintf(digits, sizeof digits, "%d", n);
    for (const char *c = digits; *c; c++) {
        int next[SUMS] = {0};
        for (int s = 0; s < SUMS; s++) {
            for (int d = 0; d < 10 && smaller[s] > 0; d++) next[s + d] += smaller[s];
        }
        for (int d = 0; d < *c - '0'; d++) next[own + d]++;
        own += *c - '0';
        memcpy(smaller, next, sizeof next);
    }
    smaller[own]++; /* n itself */
    smaller[0]--;   /* the number 0 */
    int max = 0, groups = 0;
    for (int s = 0; s < SUMS; s++) max = imax(max, smaller[s]);
    for (int s = 0; s < SUMS; s++) groups += smaller[s] == max;
    return groups;
}
//// sub
`free[s]` counts => `smaller[s]` counts
and become free, => and become smaller,
//// test
TEST(examples) {
    CHECK_INT(4, count_largest_group(13));
    CHECK_INT(2, count_largest_group(2));
    CHECK_INT(6, count_largest_group(15));
    CHECK_INT(5, count_largest_group(24));
    CHECK_INT(1, count_largest_group(10000));
}
