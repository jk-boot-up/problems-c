#include "reverse_string_two.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("bacdfeg", reverse_str("abcdefg", 2));
    CHECK_STR_FREE("bacd", reverse_str("abcd", 2));
    CHECK_STR_FREE("cba", reverse_str("abc", 5));
    CHECK_STR_FREE("abc", reverse_str("abc", 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
