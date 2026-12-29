#include "add_binary.h"
#include "test.h"

TEST(adds) {
    CHECK_STR_FREE("100", add_binary("11", "1"));
    CHECK_STR_FREE("10101", add_binary("1010", "1011"));
    CHECK_STR_FREE("0", add_binary("0", "0"));
    CHECK_STR_FREE("11110", add_binary("1111", "1111"));
}

TEST(longer_than_any_integer) {
    char a[101], expected[102];
    memset(a, '1', 100);
    a[100] = '\0';
    memset(expected, '0', 101); /* 111...1 + 1 = 1000...0 */
    expected[0] = '1';
    expected[101] = '\0';
    CHECK_STR_FREE(expected, add_binary(a, "1"));
}

int main(void) {
    RUN(adds);
    RUN(longer_than_any_integer);
    return test_failures != 0;
}
