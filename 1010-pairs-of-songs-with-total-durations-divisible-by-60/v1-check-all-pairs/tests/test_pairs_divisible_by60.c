#include "pairs_divisible_by60.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, num_pairs_divisible_by60(INTS(30, 20, 150, 100, 40)));
    CHECK_INT(3, num_pairs_divisible_by60(INTS(60, 60, 60)));
    CHECK_INT(0, num_pairs_divisible_by60(INTS(1)));
    CHECK_INT(1, num_pairs_divisible_by60(INTS(418, 204, 77, 278, 239, 457, 284, 263, 372, 279, 476, 416, 360, 18)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
