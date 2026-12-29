#include "special_binary_string.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("11100100", make_largest_special("11011000"));
    CHECK_STR_FREE("10", make_largest_special("10"));
    CHECK_STR_FREE("110010", make_largest_special("101100"));
    CHECK_STR_FREE("1110010010", make_largest_special("1011011000"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
