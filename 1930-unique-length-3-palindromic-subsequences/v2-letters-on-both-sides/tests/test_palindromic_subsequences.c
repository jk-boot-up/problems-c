#include "palindromic_subsequences.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, count_palindromic_subsequence("aabca"));
    CHECK_INT(0, count_palindromic_subsequence("adc"));
    CHECK_INT(4, count_palindromic_subsequence("bbcbaba"));
    CHECK_INT(1, count_palindromic_subsequence("aaaa"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
