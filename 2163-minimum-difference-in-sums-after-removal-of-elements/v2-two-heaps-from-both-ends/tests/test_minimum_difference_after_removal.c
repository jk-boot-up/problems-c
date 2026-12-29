#include "minimum_difference_after_removal.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(-1, minimum_difference(INTS(3, 1, 2)));
    CHECK_INT(1, minimum_difference(INTS(7, 9, 5, 8, 1, 3)));
    CHECK_INT(-18, minimum_difference(INTS(1, 2, 3, 4, 5, 6, 7, 8, 9)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
