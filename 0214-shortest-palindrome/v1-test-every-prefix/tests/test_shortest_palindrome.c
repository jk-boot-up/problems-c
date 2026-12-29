#include "shortest_palindrome.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("aaacecaaa", shortest_palindrome("aacecaaa"));
    CHECK_STR_FREE("dcbabcd", shortest_palindrome("abcd"));
    CHECK_STR_FREE("", shortest_palindrome(""));
    CHECK_STR_FREE("aba", shortest_palindrome("aba"));
    CHECK_STR_FREE("aaa", shortest_palindrome("aaa"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
