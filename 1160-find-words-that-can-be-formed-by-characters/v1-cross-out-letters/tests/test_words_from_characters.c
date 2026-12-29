#include "words_from_characters.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, count_characters(STRS("cat", "bt", "hat", "tree"), "atach"));
    CHECK_INT(10, count_characters(STRS("hello", "world", "leetcode"), "welldonehoneyr"));
    CHECK_INT(0, count_characters(STRS("aa"), "a"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
