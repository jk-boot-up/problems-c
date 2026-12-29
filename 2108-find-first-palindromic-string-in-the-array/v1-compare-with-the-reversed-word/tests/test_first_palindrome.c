#include "first_palindrome.h"
#include "test.h"

TEST(examples) {
    CHECK_STR("ada", first_palindrome(STRS("abc", "car", "ada", "racecar", "cool")));
    CHECK_STR("racecar", first_palindrome(STRS("notapalindrome", "racecar")));
    CHECK_STR("", first_palindrome(STRS("def", "ghi")));
    CHECK_STR("a", first_palindrome(STRS("ab", "a")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
