#include "merge_stones.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(20, merge_stones(INTS(3, 2, 4, 1), 2));
    CHECK_INT(-1, merge_stones(INTS(3, 2, 4, 1), 3));
    CHECK_INT(25, merge_stones(INTS(3, 5, 1, 2, 6), 3));
    CHECK_INT(0, merge_stones(INTS(7), 5));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
