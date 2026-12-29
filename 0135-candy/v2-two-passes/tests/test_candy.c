#include "candy.h"
#include "test.h"

TEST(valley) {
    CHECK_INT(5, candy(INTS(1, 0, 2)));
}

TEST(equal_neighbours) {
    CHECK_INT(4, candy(INTS(1, 2, 2)));
}

TEST(decreasing) {
    CHECK_INT(6, candy(INTS(3, 2, 1)));
}

TEST(single) {
    CHECK_INT(1, candy(INTS(7)));
}

int main(void) {
    RUN(valley);
    RUN(equal_neighbours);
    RUN(decreasing);
    RUN(single);
    return test_failures != 0;
}
