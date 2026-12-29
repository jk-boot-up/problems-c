#include "house_robber_ii.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, rob(INTS(2, 3, 2)));
    CHECK_INT(4, rob(INTS(1, 2, 3, 1)));
    CHECK_INT(3, rob(INTS(1, 2, 3)));
    CHECK_INT(5, rob(INTS(5)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
