#include "kth_smallest_pair_distance.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(0, smallest_distance_pair(INTS(1, 3, 1), 1));
    CHECK_INT(0, smallest_distance_pair(INTS(1, 1, 1), 2));
    CHECK_INT(5, smallest_distance_pair(INTS(1, 6, 1), 3));
    CHECK_INT(3, smallest_distance_pair(INTS(9, 1, 4, 12, 6), 4));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
