#include "longest_maximum_and.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, longest_subarray(INTS(1, 2, 3, 3, 2, 2)));
    CHECK_INT(1, longest_subarray(INTS(1, 2, 3, 4)));
    CHECK_INT(3, longest_subarray(INTS(5, 5, 1, 5, 5, 5)));
    CHECK_INT(1, longest_subarray(INTS(2, 2, 2, 3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
