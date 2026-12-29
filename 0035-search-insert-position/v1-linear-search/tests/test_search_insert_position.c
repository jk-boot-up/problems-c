#include "search_insert_position.h"
#include "test.h"

TEST(finds) {
    int nums[] = {1, 3, 5, 6};
    CHECK_INT(2, search_insert(nums, 4, 5));
    CHECK_INT(1, search_insert(nums, 4, 2));
    CHECK_INT(4, search_insert(nums, 4, 7));
    CHECK_INT(0, search_insert(nums, 4, 0));
    CHECK_INT(0, search_insert(nums, 4, 1));
    CHECK_INT(3, search_insert(nums, 4, 6));
}

int main(void) {
    RUN(finds);
    return test_failures != 0;
}
