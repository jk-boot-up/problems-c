#include "matching_subsequences.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, num_matching_subseq("abcde", STRS("a", "bb", "acd", "ace")));
    CHECK_INT(2, num_matching_subseq("dsahjpjauf", STRS("ahjpjau", "ja", "ahbwzgqnuk", "tnmlanowax")));
    CHECK_INT(1, num_matching_subseq("aab", STRS("aa", "aaa")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
