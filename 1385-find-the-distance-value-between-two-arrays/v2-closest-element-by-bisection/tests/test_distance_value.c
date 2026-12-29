#include "distance_value.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, find_the_distance_value(INTS(4, 5, 8), INTS(10, 9, 1, 8), 2));
    CHECK_INT(2, find_the_distance_value(INTS(1, 4, 2, 3), INTS(-4, -3, 6, 10, 20, 30), 3));
    CHECK_INT(1, find_the_distance_value(INTS(2, 1, 100, 3), INTS(-5, -2, 10, -3, 7), 6));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
