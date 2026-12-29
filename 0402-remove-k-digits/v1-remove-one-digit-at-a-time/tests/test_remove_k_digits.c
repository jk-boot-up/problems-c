#include "remove_k_digits.h"
#include "test.h"

TEST(smallest) {
    CHECK_STR_FREE("1219", remove_k_digits("1432219", 3));
    CHECK_STR_FREE("200", remove_k_digits("10200", 1));
    CHECK_STR_FREE("0", remove_k_digits("10", 2));
    CHECK_STR_FREE("11", remove_k_digits("112", 1));
    CHECK_STR_FREE("0", remove_k_digits("9", 1));
    CHECK_STR_FREE("123", remove_k_digits("123456", 3));
    CHECK_STR_FREE("0", remove_k_digits("100", 1));
    CHECK_STR_FREE("33", remove_k_digits("5337", 2));
}

int main(void) {
    RUN(smallest);
    return test_failures != 0;
}
