#include "str_str.h"
#include "test.h"

TEST(finds) {
    CHECK_INT(0, str_str("sadbutsad", "sad"));
    CHECK_INT(-1, str_str("leetcode", "leeto"));
    CHECK_INT(3, str_str("aaaaab", "aab"));
    CHECK_INT(2, str_str("abc", "c"));
    CHECK_INT(4, str_str("mississippi", "issip"));
}

int main(void) {
    RUN(finds);
    return test_failures != 0;
}
