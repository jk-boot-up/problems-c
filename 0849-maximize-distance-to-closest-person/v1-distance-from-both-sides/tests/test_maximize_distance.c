#include "maximize_distance.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, max_dist_to_closest(INTS(1, 0, 0, 0, 1, 0, 1)));
    CHECK_INT(3, max_dist_to_closest(INTS(1, 0, 0, 0)));
    CHECK_INT(1, max_dist_to_closest(INTS(0, 1)));
    CHECK_INT(3, max_dist_to_closest(INTS(0, 0, 0, 1, 0, 0, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
