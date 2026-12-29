#include "longest_common_subsequence.h"
#include "test.h"

TEST(lengths) {
    CHECK_INT(3, longest_common_subsequence("abcde", "ace"));
    CHECK_INT(3, longest_common_subsequence("abc", "abc"));
    CHECK_INT(0, longest_common_subsequence("abc", "def"));
    CHECK_INT(1, longest_common_subsequence("bsbininm", "jmjkbkjkv"));
}

int main(void) {
    RUN(lengths);
    return test_failures != 0;
}
