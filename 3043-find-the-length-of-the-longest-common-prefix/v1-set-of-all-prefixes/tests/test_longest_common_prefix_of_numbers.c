#include "longest_common_prefix_of_numbers.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, longest_common_prefix(INTS(1, 10, 100), INTS(1000)));
    CHECK_INT(0, longest_common_prefix(INTS(1, 2, 3), INTS(4, 4, 4)));
    CHECK_INT(4, longest_common_prefix(INTS(5655359, 13), INTS(56554, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
