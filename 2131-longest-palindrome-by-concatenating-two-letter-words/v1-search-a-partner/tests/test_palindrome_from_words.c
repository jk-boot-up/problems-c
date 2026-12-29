#include "palindrome_from_words.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, longest_palindrome(STRS("lc", "cl", "gg")));
    CHECK_INT(8, longest_palindrome(STRS("ab", "ty", "yt", "lc", "cl", "ab")));
    CHECK_INT(2, longest_palindrome(STRS("cc", "ll", "xx")));
    CHECK_INT(6, longest_palindrome(STRS("aa", "aa", "aa")));
    CHECK_INT(0, longest_palindrome(STRS("ab", "ab")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
