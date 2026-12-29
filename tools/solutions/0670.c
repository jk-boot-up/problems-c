//// h
/* Returns the largest number that results from swapping at most two digits of num (0 to 100,000,000). */
int maximum_swap(int num);
//// v1
static void swap(char *a, char *b) {
    char t = *a;
    *a = *b;
    *b = t;
}

int maximum_swap(int num) {
    char digits[12];
    int n = snprintf(digits, sizeof digits, "%d", num), best = num;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            swap(&digits[i], &digits[j]);
            best = imax(best, atoi(digits));
            swap(&digits[i], &digits[j]);
        }
    }
    return best;
}
//// v2
int maximum_swap(int num) {
    char digits[12];
    int n = snprintf(digits, sizeof digits, "%d", num), last[10] = {0};
    for (int i = 0; i < n; i++) last[digits[i] - '0'] = i;
    for (int i = 0; i < n; i++) {
        for (int big = 9; big > digits[i] - '0'; big--) {
            if (last[big] <= i) continue;
            digits[last[big]] = digits[i];
            digits[i] = (char)('0' + big);
            return atoi(digits);
        }
    }
    return num;
}
//// test
TEST(examples) {
    CHECK_INT(7236, maximum_swap(2736));
    CHECK_INT(9973, maximum_swap(9973));
    CHECK_INT(9913, maximum_swap(1993));
    CHECK_INT(98863, maximum_swap(98368));
    CHECK_INT(0, maximum_swap(0));
}
