#include "fibonacci_number.h"
#include "test.h"

TEST(values) {
    CHECK_INT(0, fib(0));
    CHECK_INT(1, fib(1));
    CHECK_INT(1, fib(2));
    CHECK_INT(2, fib(3));
    CHECK_INT(3, fib(4));
    CHECK_INT(832040, fib(30));
}

int main(void) {
    RUN(values);
    return test_failures != 0;
}
