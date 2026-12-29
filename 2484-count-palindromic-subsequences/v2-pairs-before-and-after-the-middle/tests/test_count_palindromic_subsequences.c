#include "count_palindromic_subsequences.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, count_palindromes("103301"));
    CHECK_INT(21, count_palindromes("0000000"));
    CHECK_INT(2, count_palindromes("9999900000"));
    CHECK_INT(0, count_palindromes("1234"));
    CHECK_INT(1, count_palindromes("12321"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
