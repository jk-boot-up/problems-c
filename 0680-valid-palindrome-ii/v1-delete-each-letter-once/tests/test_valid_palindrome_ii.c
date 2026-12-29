#include "valid_palindrome_ii.h"
#include "test.h"

TEST(checks) {
    CHECK(valid_palindrome("aba"));
    CHECK(valid_palindrome("abca"));
    CHECK(!valid_palindrome("abc"));
    CHECK(valid_palindrome("deeee"));
    CHECK(valid_palindrome("cbbcc"));
}

int main(void) {
    RUN(checks);
    return test_failures != 0;
}
