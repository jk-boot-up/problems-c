#include "make_complementary.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, min_moves(INTS(1, 2, 4, 3), 4));
    CHECK_INT(2, min_moves(INTS(1, 2, 2, 1), 2));
    CHECK_INT(0, min_moves(INTS(1, 2, 1, 2), 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
