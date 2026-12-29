#include "word_break_ii.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_STRVEC_ANY("[cat sand dog,cats and dog]", word_break("catsanddog", STRS("cat", "cats", "and", "sand", "dog")));
    CHECK_STRVEC_ANY("[pine apple pen apple,pine applepen apple,pineapple pen apple]",
                     word_break("pineapplepenapple", STRS("apple", "pen", "applepen", "pine", "pineapple")));
    CHECK_STRVEC("[]", word_break("catsandog", STRS("cats", "dog", "sand", "and", "cat")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
