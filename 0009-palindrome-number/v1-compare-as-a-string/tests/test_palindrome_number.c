#include "palindrome_number.h"
#include "test.h"

TEST(checks) {
    CHECK(is_palindrome(121));
    CHECK(!is_palindrome(-121));
    CHECK(!is_palindrome(10));
    CHECK(is_palindrome(0));
    CHECK(is_palindrome(1221));
    CHECK(is_palindrome(12321));
    CHECK(!is_palindrome(2147483647));
}

int main(void) {
    RUN(checks);
    return test_failures != 0;
}
