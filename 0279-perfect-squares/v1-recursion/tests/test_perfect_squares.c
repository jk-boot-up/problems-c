#include "perfect_squares.h"
#include "test.h"

TEST(counts) {
    CHECK_INT(3, num_squares(12));
    CHECK_INT(2, num_squares(13));
    CHECK_INT(1, num_squares(1));
    CHECK_INT(1, num_squares(16));
    CHECK_INT(4, num_squares(7));
}

int main(void) {
    RUN(counts);
    return test_failures != 0;
}
