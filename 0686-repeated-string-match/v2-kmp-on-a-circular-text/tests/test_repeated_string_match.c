#include "repeated_string_match.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, repeated_string_match("abcd", "cdabcdab"));
    CHECK_INT(2, repeated_string_match("a", "aa"));
    CHECK_INT(-1, repeated_string_match("abc", "wxyz"));
    CHECK_INT(4, repeated_string_match("abc", "cabcabca"));
    CHECK_INT(1, repeated_string_match("abc", "b"));
    CHECK_INT(-1, repeated_string_match("aaab", "bb"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
