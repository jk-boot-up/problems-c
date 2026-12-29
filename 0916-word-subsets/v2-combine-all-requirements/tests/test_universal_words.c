#include "universal_words.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_STRVEC("[facebook,google,leetcode]",
                 word_subsets(STRS("amazon", "apple", "facebook", "google", "leetcode"), STRS("e", "o")));
    CHECK_STRVEC("[leetcode]", word_subsets(STRS("amazon", "apple", "facebook", "google", "leetcode"), STRS("lc", "eo")));
    CHECK_STRVEC("[cccbb]", word_subsets(STRS("acaac", "cccbb", "aacbb", "caacc", "bcbbb"), STRS("c", "cc", "b")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
