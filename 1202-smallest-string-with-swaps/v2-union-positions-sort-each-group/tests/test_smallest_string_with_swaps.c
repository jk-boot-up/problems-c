#include "smallest_string_with_swaps.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("bacd", smallest_string_with_swaps("dcab", ROWS(2, {0, 3}, {1, 2})));
    CHECK_STR_FREE("abcd", smallest_string_with_swaps("dcab", ROWS(2, {0, 3}, {1, 2}, {0, 2})));
    CHECK_STR_FREE("abc", smallest_string_with_swaps("cba", ROWS(2, {0, 1}, {1, 2})));
    CHECK_STR_FREE("zyx", smallest_string_with_swaps("zyx", NULL, 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
