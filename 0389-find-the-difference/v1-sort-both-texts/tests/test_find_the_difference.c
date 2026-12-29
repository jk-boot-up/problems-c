#include "find_the_difference.h"
#include "test.h"

TEST(examples) {
    CHECK_INT('e', find_the_difference("abcd", "abcde"));
    CHECK_INT('y', find_the_difference("", "y"));
    CHECK_INT('a', find_the_difference("a", "aa"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
