#include "longest_palindromic_substring.h"
#include "test.h"

TEST(odd) {
    char *found = longest_palindrome("babad");
    CHECK(strcmp(found, "bab") == 0 || strcmp(found, "aba") == 0);
    free(found);
}

TEST(even) {
    CHECK_STR_FREE("bb", longest_palindrome("cbbd"));
}

TEST(whole) {
    CHECK_STR_FREE("racecar", longest_palindrome("racecar"));
    CHECK_STR_FREE("a", longest_palindrome("a"));
}

int main(void) {
    RUN(odd);
    RUN(even);
    RUN(whole);
    return test_failures != 0;
}
