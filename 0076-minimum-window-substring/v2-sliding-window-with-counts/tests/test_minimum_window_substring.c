#include "minimum_window_substring.h"
#include "test.h"

TEST(finds) {
    CHECK_STR_FREE("BANC", min_window("ADOBECODEBANC", "ABC"));
    CHECK_STR_FREE("a", min_window("a", "a"));
    CHECK_STR_FREE("", min_window("a", "aa"));
    CHECK_STR_FREE("b", min_window("ab", "b"));
    CHECK_STR_FREE("aaa", min_window("aaflslflsldkalskaaa", "aaa"));
}

int main(void) {
    RUN(finds);
    return test_failures != 0;
}
