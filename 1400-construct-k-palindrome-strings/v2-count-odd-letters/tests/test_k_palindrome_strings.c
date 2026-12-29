#include "k_palindrome_strings.h"
#include "test.h"

TEST(examples) {
    CHECK(can_construct("annabelle", 2));
    CHECK(!can_construct("leetcode", 3));
    CHECK(can_construct("true", 4));
    CHECK(!can_construct("aa", 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
