#include "add_strings.h"
#include "test.h"

TEST(sums) {
    CHECK_STR_FREE("134", add_strings("11", "123"));
    CHECK_STR_FREE("533", add_strings("456", "77"));
    CHECK_STR_FREE("0", add_strings("0", "0"));
    CHECK_STR_FREE("1000", add_strings("999", "1"));
    CHECK_STR_FREE("10000", add_strings("1", "9999"));
    CHECK_STR_FREE("1111111111111111110", add_strings("123456789123456789", "987654321987654321"));
}

int main(void) {
    RUN(sums);
    return test_failures != 0;
}
