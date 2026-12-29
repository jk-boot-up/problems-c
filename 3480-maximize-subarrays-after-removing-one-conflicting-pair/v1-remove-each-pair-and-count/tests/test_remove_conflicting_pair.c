#include "remove_conflicting_pair.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(9, max_subarrays(4, ROWS(2, {2, 3}, {1, 4})));
    CHECK_INT(12, max_subarrays(5, ROWS(2, {1, 2}, {2, 5}, {3, 5})));
    CHECK_INT(3, max_subarrays(2, ROWS(2, {2, 1})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
