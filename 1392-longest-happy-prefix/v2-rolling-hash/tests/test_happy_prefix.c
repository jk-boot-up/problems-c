#include "happy_prefix.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("l", longest_prefix("level"));
    CHECK_STR_FREE("abab", longest_prefix("ababab"));
    CHECK_STR_FREE("", longest_prefix("a"));
    CHECK_STR_FREE("aabaa", longest_prefix("aabaabaa"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
