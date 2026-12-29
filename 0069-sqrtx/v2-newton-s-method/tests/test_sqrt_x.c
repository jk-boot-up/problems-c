#include "sqrt_x.h"
#include "test.h"

TEST(roots) {
    CHECK_INT(0, my_sqrt(0));
    CHECK_INT(1, my_sqrt(1));
    CHECK_INT(2, my_sqrt(4));
    CHECK_INT(2, my_sqrt(8));
    CHECK_INT(3, my_sqrt(15));
    CHECK_INT(4, my_sqrt(16));
    CHECK_INT(46339, my_sqrt(2147395599));
    CHECK_INT(46340, my_sqrt(2147483647));
}

int main(void) {
    RUN(roots);
    return test_failures != 0;
}
