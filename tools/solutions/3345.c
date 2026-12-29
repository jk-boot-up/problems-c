//// h
/* Returns the smallest number >= n (n from 1 to 100) whose product of digits is divisible by t. */
int smallest_number(int n, int t);
//// v1
static int product(int x) {
    int product = 1;
    for (; x > 0; x /= 10) product *= x % 10;
    return product;
}

int smallest_number(int n, int t) {
    while (product(n) % t != 0) n++;
    return n;
}
//// v2
int smallest_number(int n, int t) {
    int front = 1, tens = n - n % 10; /* front: product of all digits but the last one */
    for (int rest = n / 10; rest > 0; rest /= 10) front *= rest % 10;
    for (int last = n % 10; last < 10; last++) {
        if (front * last % t == 0) return tens + last;
    }
    return tens + 10;
}
//// test
TEST(examples) {
    CHECK_INT(10, smallest_number(10, 2));
    CHECK_INT(16, smallest_number(15, 3));
    CHECK_INT(20, smallest_number(11, 10));
    CHECK_INT(100, smallest_number(100, 7));
    CHECK_INT(7, smallest_number(1, 7));
}
