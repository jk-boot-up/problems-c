#include "last_stone_weight.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, last_stone_weight(INTS(2, 7, 4, 1, 8, 1)));
    CHECK_INT(1, last_stone_weight(INTS(1)));
    CHECK_INT(0, last_stone_weight(INTS(3, 3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
