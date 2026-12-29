#include "binary_search.h"
#include "test.h"

TEST(searches) {
    int nums[] = {-1, 0, 3, 5, 9, 12};
    CHECK_INT(4, search(nums, 6, 9));
    CHECK_INT(-1, search(nums, 6, 2));
    CHECK_INT(0, search(nums, 6, -1));
    CHECK_INT(5, search(nums, 6, 12));
    CHECK_INT(-1, search(nums, 6, 13));
}

int main(void) {
    RUN(searches);
    return test_failures != 0;
}
