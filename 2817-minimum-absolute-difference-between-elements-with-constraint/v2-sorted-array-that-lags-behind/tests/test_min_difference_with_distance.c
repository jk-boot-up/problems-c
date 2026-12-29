#include "min_difference_with_distance.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(0, min_absolute_difference(INTS(4, 3, 2, 4), 2));
    CHECK_INT(1, min_absolute_difference(INTS(5, 3, 2, 10, 15), 1));
    CHECK_INT(3, min_absolute_difference(INTS(1, 2, 3, 4), 3));
    CHECK_INT(0, min_absolute_difference(INTS(7), 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
