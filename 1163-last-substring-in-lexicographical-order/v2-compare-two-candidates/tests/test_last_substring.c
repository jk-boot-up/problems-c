#include "last_substring.h"
#include "test.h"

TEST(examples) {
    CHECK_STR("bab", last_substring("abab"));
    CHECK_STR("tcode", last_substring("leetcode"));
    CHECK_STR("zz", last_substring("azbzz"));
    CHECK_STR("aaaa", last_substring("aaaa"));
    CHECK_STR("cb", last_substring("cacacb"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
