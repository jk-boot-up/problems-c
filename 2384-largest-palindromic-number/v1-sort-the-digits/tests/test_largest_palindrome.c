#include "largest_palindrome.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("7449447", largest_palindromic("444947137"));
    CHECK_STR_FREE("9", largest_palindromic("00009"));
    CHECK_STR_FREE("0", largest_palindromic("0000"));
    CHECK_STR_FREE("1001", largest_palindromic("0011"));
    CHECK_STR_FREE("0", largest_palindromic("0"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
