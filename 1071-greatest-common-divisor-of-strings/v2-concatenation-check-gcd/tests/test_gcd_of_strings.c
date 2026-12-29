#include "gcd_of_strings.h"
#include "test.h"

TEST(divides) {
    CHECK_STR_FREE("ABC", gcd_of_strings("ABCABC", "ABC"));
    CHECK_STR_FREE("AB", gcd_of_strings("ABABAB", "ABAB"));
    CHECK_STR_FREE("", gcd_of_strings("LEET", "CODE"));
}

int main(void) {
    RUN(divides);
    return test_failures != 0;
}
