#include "tribonacci.h"
#include "test.h"

TEST(values) {
    CHECK_INT(0, tribonacci(0));
    CHECK_INT(1, tribonacci(1));
    CHECK_INT(1, tribonacci(2));
    CHECK_INT(4, tribonacci(4));
    CHECK_INT(1389537, tribonacci(25));
    CHECK_INT(2082876103, tribonacci(37));
}

int main(void) {
    RUN(values);
    return test_failures != 0;
}
