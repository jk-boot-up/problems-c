#include "consecutive_ones.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, min_moves(INTS(1, 0, 0, 1, 0, 1), 2));
    CHECK_INT(5, min_moves(INTS(1, 0, 0, 0, 0, 0, 1, 1), 3));
    CHECK_INT(0, min_moves(INTS(1, 1, 0, 1), 2));
    CHECK_INT(0, min_moves(INTS(0, 1), 1));
    CHECK_INT(4, min_moves(INTS(1, 0, 1, 0, 1, 0, 1), 4));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
