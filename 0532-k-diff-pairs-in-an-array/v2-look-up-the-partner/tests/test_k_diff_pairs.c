#include "k_diff_pairs.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, find_pairs(INTS(3, 1, 4, 1, 5), 2));
    CHECK_INT(4, find_pairs(INTS(1, 2, 3, 4, 5), 1));
    CHECK_INT(1, find_pairs(INTS(1, 3, 1, 5, 4), 0));
    CHECK_INT(2, find_pairs(INTS(-1, -3, 1, 1), 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
