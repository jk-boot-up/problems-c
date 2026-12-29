#include "repeated_substring_pattern.h"
#include "test.h"

TEST(check) {
    CHECK(repeated_substring_pattern("abab"));
    CHECK(!repeated_substring_pattern("aba"));
    CHECK(repeated_substring_pattern("abcabcabcabc"));
    CHECK(!repeated_substring_pattern("a"));
    CHECK(repeated_substring_pattern("aa"));
    CHECK(!repeated_substring_pattern("abac"));
    CHECK(repeated_substring_pattern("abaababaab"));
    CHECK(!repeated_substring_pattern("aabaaba"));
}

int main(void) {
    RUN(check);
    return test_failures != 0;
}
