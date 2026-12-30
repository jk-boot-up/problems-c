//// h
/* s is a binary number that starts with 1. Even numbers are halved, 1 is added to odd ones. Returns the steps down to 1. */
int num_steps(const char *s);
//// v1
int num_steps(const char *s) {
    int n = (int)strlen(s), steps = 0;
    char *bits = xmalloc((size_t)n + 1); /* room for one more digit */
    memcpy(bits, s, (size_t)n);
    for (; n > 1; steps++) {
        if (bits[n - 1] == '0') {
            n--;
            continue;
        }
        int i = n - 1;
        while (i >= 0 && bits[i] == '1') bits[i--] = '0';
        if (i >= 0) {
            bits[i] = '1';
        } else { /* only ones: the result is a 1 with n zeros */
            bits[0] = '1';
            bits[n++] = '0';
        }
    }
    free(bits);
    return steps;
}
//// v2
int num_steps(const char *s) {
    int steps = 0, carry = 0;
    for (int i = (int)strlen(s) - 1; i > 0; i--) {
        if (s[i] - '0' + carry == 1) { /* odd: add 1, then halve */
            steps += 2;
            carry = 1;
        } else {
            steps++;
        }
    }
    return steps + carry;
}
//// test
TEST(examples) {
    CHECK_INT(6, num_steps("1101"));
    CHECK_INT(1, num_steps("10"));
    CHECK_INT(0, num_steps("1"));
    CHECK_INT(9, num_steps("11111111"));
}
