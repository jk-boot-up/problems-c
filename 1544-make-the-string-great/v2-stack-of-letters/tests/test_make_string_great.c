#include "make_string_great.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("leetcode", make_good("leEeetcode"));
    CHECK_STR_FREE("", make_good("abBAcC"));
    CHECK_STR_FREE("s", make_good("s"));
    CHECK_STR_FREE("aa", make_good("aa"));
    CHECK_STR_FREE("", make_good("PpXxPxXp"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
