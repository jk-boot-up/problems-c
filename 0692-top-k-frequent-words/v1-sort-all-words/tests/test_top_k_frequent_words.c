#include "top_k_frequent_words.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_STRVEC("[i,love]", top_k_frequent(STRS("i", "love", "leetcode", "i", "love", "coding"), 2));
    CHECK_STRVEC("[the,is,sunny,day]", top_k_frequent(STRS("the", "day", "is", "sunny", "the", "the", "the", "sunny", "is", "is"), 4));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
