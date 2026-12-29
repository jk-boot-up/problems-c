#include "put_marbles_in_bags.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, put_marbles(INTS(1, 3, 5, 1), 2));
    CHECK_INT(0, put_marbles(INTS(1, 3), 2));
    CHECK_INT(0, put_marbles(INTS(5, 6, 7), 1));
    CHECK_INT(3, put_marbles(INTS(1, 4, 2, 5, 2), 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
