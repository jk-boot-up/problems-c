#include "remove_duplicates_ii.h"
#include "test.h"

TEST(example1) {
    int nums[] = {1, 1, 1, 2, 2, 3};
    int k = remove_duplicates(nums, 6);
    CHECK_ARR(nums, k, 1, 1, 2, 2, 3);
}

TEST(example2) {
    int nums[] = {0, 0, 1, 1, 1, 1, 2, 3, 3};
    int k = remove_duplicates(nums, 9);
    CHECK_ARR(nums, k, 0, 0, 1, 1, 2, 3, 3);
}

TEST(short_arrays) {
    CHECK_INT(1, remove_duplicates(INTS(1)));
    CHECK_INT(2, remove_duplicates(INTS(1, 1)));
}

int main(void) {
    RUN(example1);
    RUN(example2);
    RUN(short_arrays);
    return test_failures != 0;
}
