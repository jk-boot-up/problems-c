#include "search_rotated_array.h"
#include "test.h"

TEST(searches) {
    int nums[] = {4, 5, 6, 7, 0, 1, 2};
    CHECK_INT(4, search(nums, 7, 0));
    CHECK_INT(-1, search(nums, 7, 3));
    CHECK_INT(0, search(nums, 7, 4));
    CHECK_INT(6, search(nums, 7, 2));
    CHECK_INT(3, search(nums, 7, 7));
}

TEST(single) {
    CHECK_INT(-1, search(INTS(1), 0));
    CHECK_INT(0, search(INTS(1), 1));
}

int main(void) {
    RUN(searches);
    RUN(single);
    return test_failures != 0;
}
