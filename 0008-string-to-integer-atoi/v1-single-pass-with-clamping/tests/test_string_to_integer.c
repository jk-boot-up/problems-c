#include "string_to_integer.h"
#include "test.h"

TEST(converts) {
    CHECK_INT(42, my_atoi("42"));
    CHECK_INT(-42, my_atoi("   -042"));
    CHECK_INT(1337, my_atoi("1337c0d3"));
    CHECK_INT(0, my_atoi("0-1"));
    CHECK_INT(0, my_atoi("words and 987"));
    CHECK_INT(INT_MIN, my_atoi("-91283472332"));
    CHECK_INT(INT_MAX, my_atoi("2147483648"));
    CHECK_INT(0, my_atoi(""));
}

int main(void) {
    RUN(converts);
    return test_failures != 0;
}
