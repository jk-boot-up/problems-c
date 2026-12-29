#include "beautiful_towers.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(13, maximum_sum_of_heights(INTS(5, 3, 4, 1, 1)));
    CHECK_INT(22, maximum_sum_of_heights(INTS(6, 5, 3, 9, 2, 7)));
    CHECK_INT(18, maximum_sum_of_heights(INTS(3, 2, 5, 5, 2, 3)));
    CHECK_INT(3000000000, maximum_sum_of_heights(INTS(1000000000, 1000000000, 1000000000)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
