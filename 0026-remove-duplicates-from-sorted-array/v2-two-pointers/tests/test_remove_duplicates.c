#include "remove_duplicates.h"
#include "test.h"

TEST(example1) {
    int nums[] = {1, 1, 2};
    int k = remove_duplicates(nums, 3);
    CHECK_ARR(nums, k, 1, 2);
}

TEST(example2) {
    int nums[] = {0, 0, 1, 1, 1, 2, 2, 3, 3, 4};
    int k = remove_duplicates(nums, 10);
    CHECK_ARR(nums, k, 0, 1, 2, 3, 4);
}

TEST(single_element) {
    CHECK_INT(1, remove_duplicates(INTS(5)));
}

TEST(all_same) {
    CHECK_INT(1, remove_duplicates(INTS(2, 2, 2, 2)));
}

int main(void) {
    RUN(example1);
    RUN(example2);
    RUN(single_element);
    RUN(all_same);
    return test_failures != 0;
}
