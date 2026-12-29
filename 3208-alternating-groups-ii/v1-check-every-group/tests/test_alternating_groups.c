#include "alternating_groups.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, number_of_alternating_groups(INTS(0, 1, 0, 1, 0), 3));
    CHECK_INT(2, number_of_alternating_groups(INTS(0, 1, 0, 0, 1, 0, 1), 6));
    CHECK_INT(0, number_of_alternating_groups(INTS(1, 1, 0, 1), 4));
    CHECK_INT(4, number_of_alternating_groups(INTS(0, 1, 0, 1), 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
