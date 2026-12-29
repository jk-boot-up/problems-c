#include "longest_palindrome.h"
#include "test.h"

TEST(length) {
    CHECK_INT(7, longest_palindrome("abccccdd"));
    CHECK_INT(1, longest_palindrome("a"));
    CHECK_INT(1, longest_palindrome("Aa"));
    CHECK_INT(2, longest_palindrome("bb"));
    CHECK_INT(3, longest_palindrome("ccc"));
    CHECK_INT(1, longest_palindrome("abc"));
    CHECK_INT(8, longest_palindrome("aabbccdd"));
}

int main(void) {
    RUN(length);
    return test_failures != 0;
}
