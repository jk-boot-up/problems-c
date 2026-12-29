#include "dice_rolls_target_sum.h"
#include "test.h"

TEST(ways) {
    CHECK_INT(1, num_rolls_to_target(1, 6, 3));
    CHECK_INT(6, num_rolls_to_target(2, 6, 7));
    CHECK_INT(222616187, num_rolls_to_target(30, 30, 500));
    CHECK_INT(0, num_rolls_to_target(2, 6, 13));
    CHECK_INT(3, num_rolls_to_target(3, 2, 4));
}

int main(void) {
    RUN(ways);
    return test_failures != 0;
}
