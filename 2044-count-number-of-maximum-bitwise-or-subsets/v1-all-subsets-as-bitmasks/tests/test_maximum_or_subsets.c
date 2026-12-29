#include "maximum_or_subsets.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, count_max_or_subsets(INTS(3, 1)));
    CHECK_INT(7, count_max_or_subsets(INTS(2, 2, 2)));
    CHECK_INT(6, count_max_or_subsets(INTS(3, 2, 1, 5)));
    CHECK_INT(1, count_max_or_subsets(INTS(4)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
