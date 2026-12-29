#include "maximal_square.h"
#include "test.h"

TEST(example) {
    CHECK_INT(4, maximal_square(CGRID(5, "10100", "10111", "11111", "10010")));
}

TEST(small) {
    CHECK_INT(1, maximal_square(CGRID(2, "01", "10")));
    CHECK_INT(0, maximal_square(CGRID(1, "0")));
}

TEST(full) {
    CHECK_INT(9, maximal_square(CGRID(3, "111", "111", "111")));
}

int main(void) {
    RUN(example);
    RUN(small);
    RUN(full);
    return test_failures != 0;
}
