#include "last_stone_weight.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, last_stone_weight_ii(INTS(2, 7, 4, 1, 8, 1)));
    CHECK_INT(5, last_stone_weight_ii(INTS(31, 26, 33, 21, 40)));
    CHECK_INT(3, last_stone_weight_ii(INTS(3)));
    CHECK_INT(0, last_stone_weight_ii(INTS(4, 4)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
