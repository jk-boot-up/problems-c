#include "magnetic_force.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, max_distance(INTS(1, 2, 3, 4, 7), 3));
    CHECK_INT(999999999, max_distance(INTS(5, 4, 3, 2, 1, 1000000000), 2));
    CHECK_INT(1, max_distance(INTS(1, 2, 3), 3));
    CHECK_INT(5, max_distance(INTS(79, 74, 57, 22), 4));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
