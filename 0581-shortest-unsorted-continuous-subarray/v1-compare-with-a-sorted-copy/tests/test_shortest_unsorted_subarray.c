#include "shortest_unsorted_subarray.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, find_unsorted_subarray(INTS(2, 6, 4, 8, 10, 9, 15)));
    CHECK_INT(0, find_unsorted_subarray(INTS(1, 2, 3, 4)));
    CHECK_INT(0, find_unsorted_subarray(INTS(1)));
    CHECK_INT(4, find_unsorted_subarray(INTS(1, 3, 2, 2, 2)));
    CHECK_INT(2, find_unsorted_subarray(INTS(2, 1)));
    CHECK_INT(0, find_unsorted_subarray(INTS(2, 2, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
