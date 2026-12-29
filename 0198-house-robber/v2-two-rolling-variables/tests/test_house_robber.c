#include "house_robber.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, rob(INTS(1, 2, 3, 1)));
    CHECK_INT(12, rob(INTS(2, 7, 9, 3, 1)));
}

TEST(skip_two) {
    CHECK_INT(4, rob(INTS(2, 1, 1, 2)));
}

TEST(single) {
    CHECK_INT(5, rob(INTS(5)));
}

int main(void) {
    RUN(examples);
    RUN(skip_two);
    RUN(single);
    return test_failures != 0;
}
