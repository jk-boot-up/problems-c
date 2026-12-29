#include "non_overlapping_palindromes.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, max_palindromes("abaccdbbd", 3));
    CHECK_INT(0, max_palindromes("adbcda", 2));
    CHECK_INT(3, max_palindromes("abc", 1));
    CHECK_INT(2, max_palindromes("aaaaa", 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
