#include "single_element_sorted.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, single_non_duplicate(INTS(1, 1, 2, 3, 3, 4, 4, 8, 8)));
    CHECK_INT(10, single_non_duplicate(INTS(3, 3, 7, 7, 10, 11, 11)));
    CHECK_INT(5, single_non_duplicate(INTS(5)));
    CHECK_INT(1, single_non_duplicate(INTS(1, 2, 2, 3, 3)));
    CHECK_INT(9, single_non_duplicate(INTS(2, 2, 3, 3, 9)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
