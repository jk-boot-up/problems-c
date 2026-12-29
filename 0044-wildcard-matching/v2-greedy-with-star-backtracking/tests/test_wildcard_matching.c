#include "wildcard_matching.h"
#include "test.h"

TEST(matches) {
    CHECK(!is_match("aa", "a"));
    CHECK(is_match("aa", "*"));
    CHECK(!is_match("cb", "?a"));
    CHECK(is_match("adceb", "*a*b"));
    CHECK(!is_match("acdcb", "a*c?b"));
    CHECK(is_match("", "*"));
    CHECK(!is_match("abc", ""));
}

int main(void) {
    RUN(matches);
    return test_failures != 0;
}
