#include "words_in_words.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_STRVEC("[as,hero]", string_matching(STRS("mass", "as", "hero", "superhero")));
    CHECK_STRVEC("[et,code]", string_matching(STRS("leetcode", "et", "code")));
    CHECK_STRVEC("[]", string_matching(STRS("blue", "green", "bu")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
