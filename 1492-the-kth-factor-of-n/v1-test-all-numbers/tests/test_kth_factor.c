#include "kth_factor.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, kth_factor(12, 3));
    CHECK_INT(7, kth_factor(7, 2));
    CHECK_INT(-1, kth_factor(4, 4));
    CHECK_INT(1, kth_factor(1, 1));
    CHECK_INT(4, kth_factor(16, 3));
    CHECK_INT(1000, kth_factor(1000, 16));
    CHECK_INT(12, kth_factor(12, 6));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
