#include "words_containing.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[0,1]", find_words_containing(STRS("leet", "code"), 'e'));
    CHECK_VEC("[0,2]", find_words_containing(STRS("abc", "bcd", "aaaa", "cbc"), 'a'));
    CHECK_VEC("[]", find_words_containing(STRS("abc", "bcd", "aaaa", "cbc"), 'z'));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
