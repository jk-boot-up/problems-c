#include "generated_string.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("ababa", generate_string("TFTF", "ab"));
    CHECK_STR_FREE("", generate_string("TFTF", "abc"));
    CHECK_STR_FREE("a", generate_string("F", "d"));
    CHECK_STR_FREE("bb", generate_string("FF", "a"));
    CHECK_STR_FREE("baaba", generate_string("FTFF", "aa"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
