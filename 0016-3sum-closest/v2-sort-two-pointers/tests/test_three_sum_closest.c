#include "three_sum_closest.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, three_sum_closest(INTS(-1, 2, 1, -4), 1));
    CHECK_INT(0, three_sum_closest(INTS(0, 0, 0), 1));
    CHECK_INT(3, three_sum_closest(INTS(1, 1, 1, 0), 100));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
