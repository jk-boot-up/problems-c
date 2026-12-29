#include "break_palindrome.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("aaccba", break_palindrome("abccba"));
    CHECK_STR_FREE("", break_palindrome("a"));
    CHECK_STR_FREE("ab", break_palindrome("aa"));
    CHECK_STR_FREE("abb", break_palindrome("aba"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
