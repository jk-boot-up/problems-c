#include "furthest_houses.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, max_distance(INTS(1, 1, 1, 6, 1, 1, 1)));
    CHECK_INT(4, max_distance(INTS(1, 8, 3, 8, 3)));
    CHECK_INT(1, max_distance(INTS(0, 1)));
    CHECK_INT(4, max_distance(INTS(2, 3, 2, 2, 5, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
