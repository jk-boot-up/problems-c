#include "maximal_rectangle.h"
#include "test.h"

TEST(example) {
    CHECK_INT(6, maximal_rectangle(CGRID(5, "10100", "10111", "11111", "10010")));
}

TEST(small) {
    CHECK_INT(0, maximal_rectangle(CGRID(1, "0")));
    CHECK_INT(1, maximal_rectangle(CGRID(1, "1")));
}

int main(void) {
    RUN(example);
    RUN(small);
    return test_failures != 0;
}
