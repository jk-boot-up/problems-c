#include "ordered_triplet_value.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(77, maximum_triplet_value(INTS(12, 6, 1, 2, 7)));
    CHECK_INT(133, maximum_triplet_value(INTS(1, 10, 3, 4, 19)));
    CHECK_INT(0, maximum_triplet_value(INTS(1, 2, 3)));
    CHECK_INT(999999000000, maximum_triplet_value(INTS(1000000, 1, 1000000)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
