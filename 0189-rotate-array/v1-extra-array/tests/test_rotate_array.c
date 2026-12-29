#include "rotate_array.h"
#include "test.h"

TEST(example1) {
    int nums[] = {1, 2, 3, 4, 5, 6, 7};
    rotate(nums, 7, 3);
    CHECK_ARR(nums, 7, 5, 6, 7, 1, 2, 3, 4);
}

TEST(example2) {
    int nums[] = {-1, -100, 3, 99};
    rotate(nums, 4, 2);
    CHECK_ARR(nums, 4, 3, 99, -1, -100);
}

TEST(k_larger_than_length) {
    int nums[] = {1, 2};
    rotate(nums, 2, 3);
    CHECK_ARR(nums, 2, 2, 1);
}

TEST(k_zero) {
    int nums[] = {1, 2, 3};
    rotate(nums, 3, 0);
    CHECK_ARR(nums, 3, 1, 2, 3);
}

int main(void) {
    RUN(example1);
    RUN(example2);
    RUN(k_larger_than_length);
    RUN(k_zero);
    return test_failures != 0;
}
