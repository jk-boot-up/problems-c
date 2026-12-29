#include "square_pattern.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, maximum_length(INTS(5, 4, 1, 2, 2)));
    CHECK_INT(1, maximum_length(INTS(1, 3, 2, 4)));
    CHECK_INT(5, maximum_length(INTS(1, 1, 1, 1, 1, 1)));
    CHECK_INT(5, maximum_length(INTS(2, 2, 4, 4, 16, 16)));
    CHECK_INT(1, maximum_length(INTS(1000000000, 1000000000)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
