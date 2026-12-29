#include "merge_sorted_array.h"
#include "test.h"

TEST(merges_interleaved_values) {
    int nums1[] = {1, 2, 3, 0, 0, 0};
    merge(nums1, 3, INTS(2, 5, 6));
    CHECK_ARR(nums1, 6, 1, 2, 2, 3, 5, 6);
}

TEST(empty_second_array) {
    int nums1[] = {1}, nums2[1] = {0};
    merge(nums1, 1, nums2, 0);
    CHECK_ARR(nums1, 1, 1);
}

TEST(empty_first_array) {
    int nums1[] = {0};
    merge(nums1, 0, INTS(1));
    CHECK_ARR(nums1, 1, 1);
}

TEST(all_of_second_are_smaller) {
    int nums1[] = {4, 5, 6, 0, 0, 0};
    merge(nums1, 3, INTS(1, 2, 3));
    CHECK_ARR(nums1, 6, 1, 2, 3, 4, 5, 6);
}

int main(void) {
    RUN(merges_interleaved_values);
    RUN(empty_second_array);
    RUN(empty_first_array);
    RUN(all_of_second_are_smaller);
    return test_failures != 0;
}
