#include "maximum_palindromes.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, max_palindromes_after_operations(STRS("abbb", "ba", "aa")));
    CHECK_INT(2, max_palindromes_after_operations(STRS("abc", "ab")));
    CHECK_INT(1, max_palindromes_after_operations(STRS("cd", "ef", "a")));
    CHECK_INT(0, max_palindromes_after_operations(STRS("ab")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
