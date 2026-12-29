#include "contiguous_array.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, find_max_length(INTS(0, 1)));
    CHECK_INT(2, find_max_length(INTS(0, 1, 0)));
    CHECK_INT(6, find_max_length(INTS(0, 1, 1, 1, 1, 1, 0, 0, 0)));
    CHECK_INT(6, find_max_length(INTS(0, 0, 1, 0, 0, 0, 1, 1)));
    CHECK_INT(0, find_max_length(INTS(1, 1, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
