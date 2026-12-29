#include "min_moves_equal.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, min_moves(INTS(1, 2, 3)));
    CHECK_INT(0, min_moves(INTS(1, 1, 1)));
    CHECK_INT(5, min_moves(INTS(-2, 3)));
    CHECK_INT(7, min_moves(INTS(1, 2, 5, 3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
