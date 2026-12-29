#include "number_of_good_pairs.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, num_identical_pairs(INTS(1, 2, 3, 1, 1, 3)));
    CHECK_INT(6, num_identical_pairs(INTS(1, 1, 1, 1)));
    CHECK_INT(0, num_identical_pairs(INTS(1, 2, 3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
