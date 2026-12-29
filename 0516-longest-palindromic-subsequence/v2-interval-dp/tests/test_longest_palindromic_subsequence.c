#include "longest_palindromic_subsequence.h"
#include "test.h"

TEST(lengths) {
    CHECK_INT(4, longest_palindrome_subseq("bbbab"));
    CHECK_INT(2, longest_palindrome_subseq("cbbd"));
    CHECK_INT(1, longest_palindrome_subseq("a"));
    CHECK_INT(5, longest_palindrome_subseq("character"));
}

int main(void) {
    RUN(lengths);
    return test_failures != 0;
}
