#include "palindrome_pairs.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC2_ANY("[[0,1],[1,0],[2,4],[3,2]]", palindrome_pairs(STRS("abcd", "dcba", "lls", "s", "sssll")));
    CHECK_VEC2_ANY("[[0,1],[1,0]]", palindrome_pairs(STRS("bat", "tab", "cat")));
    CHECK_VEC2_ANY("[[0,1],[1,0]]", palindrome_pairs(STRS("a", "")));
    CHECK_VEC2_ANY("[]", palindrome_pairs(STRS("abc", "abd")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
