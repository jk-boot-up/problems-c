#include "maximum_candies.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, maximum_candies(INTS(5, 8, 6), 3));
    CHECK_INT(0, maximum_candies(INTS(2, 5), 11));
    CHECK_INT(4, maximum_candies(INTS(9, 9), 4));
    CHECK_INT(1, maximum_candies(INTS(3, 4), 7));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
