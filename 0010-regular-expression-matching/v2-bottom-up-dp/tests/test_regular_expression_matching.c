#include "regular_expression_matching.h"
#include "test.h"

TEST(matches) {
    CHECK(!is_match("aa", "a"));
    CHECK(is_match("aa", "a*"));
    CHECK(is_match("ab", ".*"));
    CHECK(is_match("aab", "c*a*b"));
    CHECK(!is_match("mississippi", "mis*is*p*."));
    CHECK(!is_match("ab", ".*c"));
}

int main(void) {
    RUN(matches);
    return test_failures != 0;
}
