#include "happy_string.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("c", get_happy_string(1, 3));
    CHECK_STR_FREE("", get_happy_string(1, 4));
    CHECK_STR_FREE("cab", get_happy_string(3, 9));
    CHECK_STR_FREE("abab", get_happy_string(4, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
