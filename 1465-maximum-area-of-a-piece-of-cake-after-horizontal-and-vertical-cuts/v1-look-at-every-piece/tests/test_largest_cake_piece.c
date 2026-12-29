#include "largest_cake_piece.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, max_area(5, 4, INTS(1, 2, 4), INTS(1, 3)));
    CHECK_INT(6, max_area(5, 4, INTS(3, 1), INTS(1)));
    CHECK_INT(9, max_area(5, 4, INTS(3), INTS(3)));
    CHECK_INT(81, max_area(1000000000, 1000000000, INTS(2), INTS(2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
