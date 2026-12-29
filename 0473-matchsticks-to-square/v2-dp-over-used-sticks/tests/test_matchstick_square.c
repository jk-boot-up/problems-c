#include "matchstick_square.h"
#include "test.h"

TEST(examples) {
    CHECK(makesquare(INTS(1, 1, 2, 2, 2)));
    CHECK(!makesquare(INTS(3, 3, 3, 3, 4)));
    CHECK(!makesquare(INTS(1, 2, 3)));
    CHECK(makesquare(INTS(5, 5, 5, 5, 4, 4, 4, 4, 3, 3, 3, 3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
