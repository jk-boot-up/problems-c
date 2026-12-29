#include "minimum_bag_limit.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, minimum_size(INTS(9), 2));
    CHECK_INT(2, minimum_size(INTS(2, 4, 8, 2), 4));
    CHECK_INT(7, minimum_size(INTS(7, 17), 2));
    CHECK_INT(500000000, minimum_size(INTS(1000000000, 1000000000), 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
