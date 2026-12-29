#include "pow_xn.h"
#include "test.h"

TEST(examples) {
    CHECK_NEAR(1024.0, my_pow(2.0, 10));
    CHECK_NEAR(9.261, my_pow(2.1, 3));
    CHECK_NEAR(0.25, my_pow(2.0, -2));
}

TEST(extremes) {
    CHECK_NEAR(1.0, my_pow(1.0, INT_MIN));
    CHECK_NEAR(0.0, my_pow(2.0, INT_MIN));
    CHECK_NEAR(1.0, my_pow(5.0, 0));
}

int main(void) {
    RUN(examples);
    RUN(extremes);
    return test_failures != 0;
}
