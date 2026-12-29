#include "find_all_anagrams.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[0,6]", find_anagrams("cbaebabacd", "abc"));
    CHECK_VEC("[0,1,2]", find_anagrams("abab", "ab"));
    CHECK_VEC("[]", find_anagrams("a", "ab"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
