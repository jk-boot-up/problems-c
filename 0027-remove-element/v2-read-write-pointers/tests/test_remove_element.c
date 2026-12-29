#include "remove_element.h"
#include "util.h"
#include "test.h"

TEST(example1) {
    int nums[] = {3, 2, 2, 3};
    int k = remove_element(nums, 4, 3);
    CHECK_ARR(nums, k, 2, 2);
}

TEST(example2) {
    int nums[] = {0, 1, 2, 2, 3, 0, 4, 2};
    int k = remove_element(nums, 8, 2);
    sort_ints(nums, k); /* any order is accepted */
    CHECK_ARR(nums, k, 0, 0, 1, 3, 4);
}

TEST(empty_array) {
    int nums[1] = {1};
    CHECK_INT(0, remove_element(nums, 0, 1));
}

TEST(all_removed) {
    CHECK_INT(0, remove_element(INTS(7, 7, 7), 7));
}

int main(void) {
    RUN(example1);
    RUN(example2);
    RUN(empty_array);
    RUN(all_removed);
    return test_failures != 0;
}
