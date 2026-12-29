#include "closest_palindrome.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("121", nearest_palindromic("123"));
    CHECK_STR_FREE("0", nearest_palindromic("1"));
    CHECK_STR_FREE("9", nearest_palindromic("10"));
    CHECK_STR_FREE("9", nearest_palindromic("11"));
    CHECK_STR_FREE("101", nearest_palindromic("99"));
    CHECK_STR_FREE("999", nearest_palindromic("1000"));
    CHECK_STR_FREE("1001", nearest_palindromic("999"));
    CHECK_STR_FREE("88", nearest_palindromic("89"));
    CHECK_STR_FREE("12344321", nearest_palindromic("12345678"));
}

TEST(largest_number) {
    CHECK_STR_FREE("1000000000000000001", nearest_palindromic("999999999999999999"));
}

int main(void) {
    RUN(examples);
    RUN(largest_number);
    return test_failures != 0;
}
