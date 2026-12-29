#include "maximum_ascending_sum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(65, max_ascending_sum(INTS(10, 20, 30, 5, 10, 50)));
    CHECK_INT(150, max_ascending_sum(INTS(10, 20, 30, 40, 50)));
    CHECK_INT(33, max_ascending_sum(INTS(12, 17, 15, 13, 10, 11, 12)));
    CHECK_INT(3, max_ascending_sum(INTS(3, 3, 3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
