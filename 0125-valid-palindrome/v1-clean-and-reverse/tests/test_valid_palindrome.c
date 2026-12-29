#include "valid_palindrome.h"
#include "test.h"

TEST(sentence_palindrome) {
    CHECK(is_palindrome("A man, a plan, a canal: Panama"));
}

TEST(not_palindrome) {
    CHECK(!is_palindrome("race a car"));
}

TEST(only_spaces) {
    CHECK(is_palindrome(" "));
}

TEST(digits_matter) {
    CHECK(!is_palindrome("0P"));
}

int main(void) {
    RUN(sentence_palindrome);
    RUN(not_palindrome);
    RUN(only_spaces);
    RUN(digits_matter);
    return test_failures != 0;
}
