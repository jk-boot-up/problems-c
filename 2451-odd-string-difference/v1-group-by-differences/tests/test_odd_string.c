#include "odd_string.h"
#include "test.h"

TEST(examples) {
    CHECK_STR("abc", odd_string(STRS("adc", "wzy", "abc")));
    CHECK_STR("bob", odd_string(STRS("aaa", "bob", "ccc", "ddd")));
    CHECK_STR("ba", odd_string(STRS("ba", "ab", "cd")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
