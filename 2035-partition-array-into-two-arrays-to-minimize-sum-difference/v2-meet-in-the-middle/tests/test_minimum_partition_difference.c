#include "minimum_partition_difference.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, minimum_difference(INTS(3, 9, 7, 3)));
    CHECK_INT(72, minimum_difference(INTS(-36, 36)));
    CHECK_INT(0, minimum_difference(INTS(2, -1, 0, 4, -2, -9)));
    CHECK_INT(1, minimum_difference(INTS(1, 2, 3, 4, 5, 6, 7, 8, 9, 10)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
