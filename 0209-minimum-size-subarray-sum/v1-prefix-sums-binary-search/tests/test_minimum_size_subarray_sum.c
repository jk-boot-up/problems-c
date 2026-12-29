#include "minimum_size_subarray_sum.h"
#include "test.h"

TEST(example1) {
    CHECK_INT(2, min_sub_array_len(7, INTS(2, 3, 1, 2, 4, 3)));
}

TEST(single_element_suffices) {
    CHECK_INT(1, min_sub_array_len(4, INTS(1, 4, 4)));
}

TEST(impossible) {
    CHECK_INT(0, min_sub_array_len(11, INTS(1, 1, 1, 1, 1, 1, 1, 1)));
}

int main(void) {
    RUN(example1);
    RUN(single_element_suffices);
    RUN(impossible);
    return test_failures != 0;
}
