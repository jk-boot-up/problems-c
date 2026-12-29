//// h
/* Returns the Fibonacci number F(n), where F(0) = 0 and F(1) = 1 (n <= 46). */
int fib(int n);
//// v1
int fib(int n) {
    return n < 2 ? n : fib(n - 1) + fib(n - 2);
}
//// v2
int fib(int n) {
    int a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        int c = a + b;
        a = b;
        b = c;
    }
    return a;
}
//// test
TEST(values) {
    CHECK_INT(0, fib(0));
    CHECK_INT(1, fib(1));
    CHECK_INT(1, fib(2));
    CHECK_INT(2, fib(3));
    CHECK_INT(3, fib(4));
    CHECK_INT(832040, fib(30));
}
