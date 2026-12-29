#include "multiply_strings.h"
#include "test.h"

TEST(multiplies) {
    CHECK_STR_FREE("6", multiply("2", "3"));
    CHECK_STR_FREE("56088", multiply("123", "456"));
    CHECK_STR_FREE("0", multiply("0", "52"));
    CHECK_STR_FREE("998001", multiply("999", "999"));
    CHECK_STR_FREE("1200", multiply("12", "100"));
}

int main(void) {
    RUN(multiplies);
    return test_failures != 0;
}
