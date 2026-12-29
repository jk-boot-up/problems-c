#include "valid_subsequence_two.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, maximum_length(INTS(1, 2, 3, 4, 5), 2));
    CHECK_INT(4, maximum_length(INTS(1, 4, 2, 3, 1, 4), 3));
    CHECK_INT(3, maximum_length(INTS(7, 9, 2), 1));
    CHECK_INT(2, maximum_length(INTS(1, 2), 10));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
